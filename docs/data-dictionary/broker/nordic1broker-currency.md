# Nordic1Broker Currency

Every change to a nordic1broker currency is written to the audit table with the user id and a timestamp.
The nordic1broker currency is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| broker ref | str | 10 |
| lien flag | bool | 1 |
| cargo class | code | 4 |
| deductible amount | dec | 15 |
| net amount | dec | 15 |
| line count | int | 5 |
| approved flag | bool | 1 |
| gross amount | dec | 15 |
| sum insured | dec | 15 |

Owner: Finance team.
