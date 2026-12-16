# Levant Broker Reserve

Underwriting authority limits apply to the levant broker reserve; amounts above the limit go to a referral queue.
Every change to a levant broker reserve is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| broker ref | str | 16 |
| quantity | int | 9 |
| port of loading | str | 5 |
| settlement date | date | 8 |
| reserve amount | dec | 15 |
| lien flag | bool | 1 |
| priority | int | 3 |
| cancelled flag | bool | 1 |
| created ts | ts | 26 |
| currency code | code | 3 |

Owner: Finance team.
