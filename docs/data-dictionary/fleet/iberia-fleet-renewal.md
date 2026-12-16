# Iberia Fleet Renewal

Every change to a iberia fleet renewal is written to the audit table with the user id and a timestamp.
The iberia fleet renewal is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| fleet ref | str | 16 |
| contact email | str | 80 |
| tax amount | dec | 13 |
| sum insured | dec | 15 |
| gross weight kg | dec | 11 |
| created by | str | 12 |
| surveyor ref | str | 12 |
| net amount | dec | 15 |
| expiry date | date | 8 |
| quantity | int | 9 |

Owner: Finance team.
