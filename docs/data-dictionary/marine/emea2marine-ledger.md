# Emea2Marine Ledger

Every change to a emea2marine ledger is written to the audit table with the user id and a timestamp.
The emea2marine ledger is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| marine ref | str | 16 |
| status code | code | 3 |
| country code | code | 2 |
| port of discharge | str | 5 |
| priority | int | 3 |
| rate pct | dec | 7 |
| vessel name | str | 40 |
| updated ts | ts | 26 |
| port of loading | str | 5 |
| approved flag | bool | 1 |
| created ts | ts | 26 |
| deductible amount | dec | 15 |

Owner: Claims team.
