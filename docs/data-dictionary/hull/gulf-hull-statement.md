# Gulf Hull Statement

Every change to a gulf hull statement is written to the audit table with the user id and a timestamp.
The gulf hull statement is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| hull ref | str | 10 |
| reserve amount | dec | 15 |
| gross amount | dec | 15 |
| approved flag | bool | 1 |
| peril code | code | 4 |
| expiry date | date | 8 |
| gross weight kg | dec | 11 |
| sum insured | dec | 15 |
| insured name | str | 60 |
| net amount | dec | 15 |

Owner: Finance team.
