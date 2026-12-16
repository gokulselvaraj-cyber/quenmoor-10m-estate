# Nordic1Project Cancellation

Every change to a nordic1project cancellation is written to the audit table with the user id and a timestamp.
The nordic1project cancellation is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| project ref | str | 16 |
| deductible amount | dec | 15 |
| rate pct | dec | 7 |
| lien flag | bool | 1 |
| gross weight kg | dec | 11 |
| effective date | date | 8 |
| container count | int | 5 |
| treaty ref | str | 12 |

Owner: Reinsurance team.
