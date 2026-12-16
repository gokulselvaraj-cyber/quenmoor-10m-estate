# Emea1Hull Settlement

Every change to a emea1hull settlement is written to the audit table with the user id and a timestamp.
The emea1hull settlement is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| hull ref | str | 12 |
| net amount | dec | 15 |
| container count | int | 5 |
| sum insured | dec | 15 |
| status code | code | 3 |
| created by | str | 12 |
| tax amount | dec | 13 |
| cargo class | code | 4 |
| peril code | code | 4 |
| gross weight kg | dec | 11 |
| line count | int | 5 |
| quantity | int | 9 |

Owner: Claims team.
