# Iberia1Project Warranty

Finance reconciles the iberia1project warranty totals against the ledger at the end of each period.
The nightly batch picks up open iberia1project warranty records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| project ref | str | 10 |
| country code | code | 2 |
| net amount | dec | 15 |
| container count | int | 5 |
| created by | str | 12 |
| cancelled flag | bool | 1 |
| rate pct | dec | 7 |
| peril code | code | 4 |
| surveyor ref | str | 12 |

Owner: Claims team.
