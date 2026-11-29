"""Number-command logic from the project's Python voice-processing code.

This module receives already-recognized text. It does not capture audio or send
commands over Serial; those parts are not included in the supplied excerpt.
"""

import re

_REPLACEMENTS = (
    ("الرقم هو واحد", "1"), ("رقم واحد", "1"), ("الرقم واحد", "1"), ("واحد", "1"), ("١", "1"),
    ("الرقم هو اتنين", "2"), ("الرقم هو اثنين", "2"), ("رقم اتنين", "2"), ("رقم اثنين", "2"),
    ("الرقم اتنين", "2"), ("الرقم اثنين", "2"), ("اتنين", "2"), ("اثنين", "2"), ("٢", "2"),
    ("الرقم هو تلاتة", "3"), ("الرقم هو ثلاثة", "3"), ("رقم تلاتة", "3"), ("رقم ثلاثة", "3"),
    ("الرقم تلاتة", "3"), ("الرقم ثلاثة", "3"), ("تلاتة", "3"), ("ثلاثة", "3"), ("٣", "3"),
    ("الرقم هو 1", "1"), ("الرقم هو 2", "2"), ("الرقم هو 3", "3"),
)

_NUMBER_COMMANDS = {
    "1": "move the first servo",
    "2": "move the second servo",
    "3": "move the third servo",
}


def normalize_number_text(text: str) -> str:
    """Convert supported Arabic number words and numerals into 1, 2, or 3."""
    for source, number in _REPLACEMENTS:
        text = text.replace(source, number)
    return text


def detect_number_command(text: str) -> str | None:
    """Return the project's printed command label for the first matching number."""
    normalized = normalize_number_text(text)
    for number, command in _NUMBER_COMMANDS.items():
        if re.search(rf"(?<![0-9٠-٩]){number}(?![0-9٠-٩])", normalized):
            return command
    return None
