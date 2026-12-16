# Baltic Broker Ledger

Every change to a baltic broker ledger is written to the audit table with the user id and a timestamp.
The baltic broker ledger is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| broker ref | str | 12 |
| settlement date | date | 8 |
| status code | code | 3 |
| remarks | str | 120 |
| updated ts | ts | 26 |
| voyage ref | str | 16 |
| sum insured | dec | 15 |
| surveyor ref | str | 12 |
| gross amount | dec | 15 |
| container count | int | 5 |
| priority | int | 3 |
| net amount | dec | 15 |

Owner: Claims team.
