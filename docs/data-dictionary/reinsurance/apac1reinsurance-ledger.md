# Apac1Reinsurance Ledger

The apac1reinsurance ledger is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a apac1reinsurance ledger is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| reinsurance ref | str | 16 |
| gross weight kg | dec | 11 |
| tax amount | dec | 13 |
| cancelled flag | bool | 1 |
| expiry date | date | 8 |
| gross amount | dec | 15 |
| rate pct | dec | 7 |
| net amount | dec | 15 |

Owner: Claims team.
