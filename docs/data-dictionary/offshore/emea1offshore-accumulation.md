# Emea1Offshore Accumulation

Underwriting authority limits apply to the emea1offshore accumulation; amounts above the limit go to a referral queue.
Every change to a emea1offshore accumulation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| offshore ref | str | 16 |
| net amount | dec | 15 |
| tax amount | dec | 13 |
| lien flag | bool | 1 |
| cancelled flag | bool | 1 |
| container count | int | 5 |
| reserve amount | dec | 15 |
| surveyor ref | str | 12 |
| expiry date | date | 8 |
| country code | code | 2 |
| remarks | str | 120 |
| created ts | ts | 26 |
| voyage ref | str | 16 |

Owner: Operations team.
