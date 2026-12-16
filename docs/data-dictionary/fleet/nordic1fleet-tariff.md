# Nordic1Fleet Tariff

Underwriting authority limits apply to the nordic1fleet tariff; amounts above the limit go to a referral queue.
Every change to a nordic1fleet tariff is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| fleet ref | str | 16 |
| tax amount | dec | 13 |
| insured name | str | 60 |
| contact email | str | 80 |
| line count | int | 5 |
| net amount | dec | 15 |
| settlement date | date | 8 |
| created by | str | 12 |
| gross weight kg | dec | 11 |
| country code | code | 2 |
| created ts | ts | 26 |

Owner: Operations team.
