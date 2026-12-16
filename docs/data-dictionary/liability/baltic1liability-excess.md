# Baltic1Liability Excess

Underwriting authority limits apply to the baltic1liability excess; amounts above the limit go to a referral queue.
Every change to a baltic1liability excess is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| liability ref | str | 10 |
| remarks | str | 120 |
| created ts | ts | 26 |
| tax amount | dec | 13 |
| vessel name | str | 40 |
| lien flag | bool | 1 |
| broker ref | str | 14 |
| container count | int | 5 |
| port of loading | str | 5 |
| settlement date | date | 8 |
| quantity | int | 9 |
| line count | int | 5 |

Owner: Reinsurance team.
