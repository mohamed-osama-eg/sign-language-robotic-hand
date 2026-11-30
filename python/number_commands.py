"""Normalize the supported spoken Arabic digits used by the hand prototype."""
import re

_REPLACEMENTS = {
    "1": ("الرقم هو واحد", "الرقم هو 1", "رقم واحد", "الرقم واحد", "واحدة", "واحد", "١", "1"),
    "2": ("الرقم هو اتنين", "الرقم هو اثنين", "الرقم هو 2", "رقم اتنين", "رقم اثنين", "الرقم اتنين", "الرقم اثنين", "اتنين", "اثنين", "إثنين", "٢", "2"),
    "3": ("الرقم هو تلاتة", "الرقم هو ثلاثة", "الرقم هو 3", "رقم تلاتة", "رقم ثلاثة", "الرقم تلاتة", "الرقم ثلاثة", "تلاتة", "ثلاثة", "٣", "3"),
}


def _clean_text(text: str) -> str:
    text = text.translate(str.maketrans("٠١٢٣٤٥٦٧٨٩", "0123456789"))
    text = text.replace("أ", "ا").replace("إ", "ا").replace("آ", "ا")
    text = re.sub(r"[،؛,.!?؟:]+", " ", text.lower())
    return " ".join(text.split())


def normalize_number_text(text: str) -> str:
    """Replace supported Arabic number words with the matching ASCII digit."""
    normalized = _clean_text(text)
    replacements = sorted(
        ((phrase, number) for number, phrases in _REPLACEMENTS.items() for phrase in phrases),
        key=lambda item: len(item[0]),
        reverse=True,
    )
    for phrase, number in replacements:
        normalized = re.sub(
            rf"(?<!\w){re.escape(_clean_text(phrase))}(?!\w)",
            number,
            normalized,
            flags=re.UNICODE,
        )
    return normalized


def detect_number_command(text: str) -> str | None:
    """Return '1', '2', or '3' for a supported spoken number; otherwise None."""
    normalized = normalize_number_text(text)
    for number in ("1", "2", "3"):
        if re.search(rf"(?<!\w){number}(?!\w)", normalized, flags=re.UNICODE):
            return number
    return None
