# Hull Ledger

The hull ledger is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a hull ledger is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| hull ref | str | 10 |
| remarks | str | 120 |
| sum insured | dec | 15 |
| port of loading | str | 5 |
| net amount | dec | 15 |
| cancelled flag | bool | 1 |
| line count | int | 5 |
| priority | int | 3 |
| voyage ref | str | 16 |

Owner: Underwriting team.
