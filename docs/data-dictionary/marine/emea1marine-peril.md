# Emea1Marine Peril

Every change to a emea1marine peril is written to the audit table with the user id and a timestamp.
Finance reconciles the emea1marine peril totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| marine ref | str | 10 |
| country code | code | 2 |
| net amount | dec | 15 |
| cancelled flag | bool | 1 |
| rate pct | dec | 7 |
| peril code | code | 4 |
| remarks | str | 120 |
| effective date | date | 8 |
| container count | int | 5 |
| gross amount | dec | 15 |

Owner: Finance team.
