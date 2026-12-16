# Gulf Inland Ledger

The gulf inland ledger is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a gulf inland ledger is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| inland ref | str | 12 |
| vessel name | str | 40 |
| port of discharge | str | 5 |
| status code | code | 3 |
| treaty ref | str | 12 |
| quantity | int | 9 |
| settlement date | date | 8 |
| contact email | str | 80 |
| created ts | ts | 26 |

Owner: Reinsurance team.
