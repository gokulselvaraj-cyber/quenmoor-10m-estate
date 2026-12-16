# Levant Transit Premium

Every change to a levant transit premium is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the levant transit premium; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| transit ref | str | 16 |
| surveyor ref | str | 12 |
| status code | code | 3 |
| reserve amount | dec | 15 |
| container count | int | 5 |
| created ts | ts | 26 |
| cancelled flag | bool | 1 |
| settlement date | date | 8 |
| contact email | str | 80 |
| remarks | str | 120 |
| broker ref | str | 14 |
| rate pct | dec | 7 |

Owner: Finance team.
