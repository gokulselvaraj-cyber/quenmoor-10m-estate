# Emea1Liability Reserve

Every change to a emea1liability reserve is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the emea1liability reserve; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| liability ref | str | 12 |
| cargo class | code | 4 |
| lien flag | bool | 1 |
| voyage ref | str | 16 |
| net amount | dec | 15 |
| cancelled flag | bool | 1 |
| rate pct | dec | 7 |
| updated ts | ts | 26 |
| sum insured | dec | 15 |

Owner: Claims team.
