# Gulf Fleet Policy

Every change to a gulf fleet policy is written to the audit table with the user id and a timestamp.
The gulf fleet policy is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| fleet ref | str | 16 |
| expiry date | date | 8 |
| surveyor ref | str | 12 |
| net amount | dec | 15 |
| cargo class | code | 4 |
| line count | int | 5 |
| gross weight kg | dec | 11 |
| effective date | date | 8 |
| gross amount | dec | 15 |

Owner: Reinsurance team.
