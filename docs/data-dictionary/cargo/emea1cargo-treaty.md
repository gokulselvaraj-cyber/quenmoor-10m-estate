# Emea1Cargo Treaty

Finance reconciles the emea1cargo treaty totals against the ledger at the end of each period.
Every change to a emea1cargo treaty is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| cargo ref | str | 12 |
| quantity | int | 9 |
| vessel name | str | 40 |
| priority | int | 3 |
| cancelled flag | bool | 1 |
| voyage ref | str | 16 |
| net amount | dec | 15 |
| remarks | str | 120 |
| container count | int | 5 |
| settlement date | date | 8 |
| created by | str | 12 |
| sum insured | dec | 15 |
| effective date | date | 8 |

Owner: Claims team.
