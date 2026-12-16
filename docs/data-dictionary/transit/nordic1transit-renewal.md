# Nordic1Transit Renewal

The nordic1transit renewal is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a nordic1transit renewal is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| transit ref | str | 10 |
| net amount | dec | 15 |
| expiry date | date | 8 |
| country code | code | 2 |
| tax amount | dec | 13 |
| treaty ref | str | 12 |
| deductible amount | dec | 15 |
| quantity | int | 9 |
| container count | int | 5 |
| broker ref | str | 14 |
| gross amount | dec | 15 |

Owner: Finance team.
