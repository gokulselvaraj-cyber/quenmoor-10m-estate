# Nordic1Fleet Shipment

Underwriting authority limits apply to the nordic1fleet shipment; amounts above the limit go to a referral queue.
Every change to a nordic1fleet shipment is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| fleet ref | str | 16 |
| port of loading | str | 5 |
| status code | code | 3 |
| line count | int | 5 |
| remarks | str | 120 |
| port of discharge | str | 5 |
| sum insured | dec | 15 |
| updated ts | ts | 26 |
| currency code | code | 3 |
| contact email | str | 80 |
| quantity | int | 9 |
| settlement date | date | 8 |
| voyage ref | str | 16 |

Owner: Underwriting team.
