# Nordic Hull Surveyor

The nordic hull surveyor is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a nordic hull surveyor is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| hull ref | str | 16 |
| cancelled flag | bool | 1 |
| gross weight kg | dec | 11 |
| country code | code | 2 |
| cargo class | code | 4 |
| line count | int | 5 |
| surveyor ref | str | 12 |
| status code | code | 3 |
| priority | int | 3 |
| remarks | str | 120 |
| currency code | code | 3 |
| sum insured | dec | 15 |
| peril code | code | 4 |

Owner: Claims team.
