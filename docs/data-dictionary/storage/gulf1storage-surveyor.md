# Gulf1Storage Surveyor

The gulf1storage surveyor is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a gulf1storage surveyor is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| storage ref | str | 12 |
| cancelled flag | bool | 1 |
| line count | int | 5 |
| approved flag | bool | 1 |
| deductible amount | dec | 15 |
| rate pct | dec | 7 |
| status code | code | 3 |
| created by | str | 12 |

Owner: Finance team.
