# Emea2Liability Currency

Every change to a emea2liability currency is written to the audit table with the user id and a timestamp.
Finance reconciles the emea2liability currency totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| liability ref | str | 12 |
| container count | int | 5 |
| settlement date | date | 8 |
| expiry date | date | 8 |
| vessel name | str | 40 |
| treaty ref | str | 12 |
| created by | str | 12 |
| priority | int | 3 |
| rate pct | dec | 7 |
| remarks | str | 120 |
| surveyor ref | str | 12 |

Owner: Underwriting team.
