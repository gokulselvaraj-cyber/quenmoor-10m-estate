# Amer1Marine Surveyor

Underwriting authority limits apply to the amer1marine surveyor; amounts above the limit go to a referral queue.
Every change to a amer1marine surveyor is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| marine ref | str | 12 |
| insured name | str | 60 |
| created ts | ts | 26 |
| reserve amount | dec | 15 |
| broker ref | str | 14 |
| voyage ref | str | 16 |
| priority | int | 3 |
| updated ts | ts | 26 |
| settlement date | date | 8 |
| quantity | int | 9 |
| country code | code | 2 |
| cancelled flag | bool | 1 |
| surveyor ref | str | 12 |

Owner: Reinsurance team.
