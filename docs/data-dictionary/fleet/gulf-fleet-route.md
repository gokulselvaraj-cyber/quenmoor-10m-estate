# Gulf Fleet Route

Every change to a gulf fleet route is written to the audit table with the user id and a timestamp.
The gulf fleet route is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| fleet ref | str | 16 |
| gross amount | dec | 15 |
| cancelled flag | bool | 1 |
| currency code | code | 3 |
| approved flag | bool | 1 |
| gross weight kg | dec | 11 |
| treaty ref | str | 12 |
| lien flag | bool | 1 |
| priority | int | 3 |
| status code | code | 3 |
| tax amount | dec | 13 |
| line count | int | 5 |

Owner: Reinsurance team.
