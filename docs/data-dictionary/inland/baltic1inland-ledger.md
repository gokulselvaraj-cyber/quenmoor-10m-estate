# Baltic1Inland Ledger

Every change to a baltic1inland ledger is written to the audit table with the user id and a timestamp.
The baltic1inland ledger is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| inland ref | str | 10 |
| approved flag | bool | 1 |
| line count | int | 5 |
| expiry date | date | 8 |
| gross weight kg | dec | 11 |
| vessel name | str | 40 |
| deductible amount | dec | 15 |
| container count | int | 5 |
| port of discharge | str | 5 |
| created ts | ts | 26 |
| voyage ref | str | 16 |
| created by | str | 12 |

Owner: Reinsurance team.
