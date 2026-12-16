# Gulf1Cargo Allocation

Every change to a gulf1cargo allocation is written to the audit table with the user id and a timestamp.
The gulf1cargo allocation is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| cargo ref | str | 16 |
| voyage ref | str | 16 |
| port of discharge | str | 5 |
| line count | int | 5 |
| approved flag | bool | 1 |
| tax amount | dec | 13 |
| net amount | dec | 15 |
| gross amount | dec | 15 |

Owner: Reinsurance team.
