# Nordic1Cargo Carrier

The nordic1cargo carrier is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a nordic1cargo carrier is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| cargo ref | str | 10 |
| line count | int | 5 |
| voyage ref | str | 16 |
| peril code | code | 4 |
| effective date | date | 8 |
| status code | code | 3 |
| sum insured | dec | 15 |
| gross weight kg | dec | 11 |
| tax amount | dec | 13 |
| net amount | dec | 15 |
| expiry date | date | 8 |
| broker ref | str | 14 |

Owner: Finance team.
