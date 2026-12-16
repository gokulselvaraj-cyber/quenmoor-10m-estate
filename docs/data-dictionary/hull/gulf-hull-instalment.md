# Gulf Hull Instalment

Every change to a gulf hull instalment is written to the audit table with the user id and a timestamp.
The gulf hull instalment is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| hull ref | str | 12 |
| peril code | code | 4 |
| effective date | date | 8 |
| treaty ref | str | 12 |
| net amount | dec | 15 |
| gross weight kg | dec | 11 |
| expiry date | date | 8 |
| approved flag | bool | 1 |

Owner: Claims team.
