# Apac Fleet Inspection

The nightly batch picks up open apac fleet inspection records and carries them into the bordereau extract.
Finance reconciles the apac fleet inspection totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| fleet ref | str | 16 |
| port of loading | str | 5 |
| rate pct | dec | 7 |
| country code | code | 2 |
| surveyor ref | str | 12 |
| voyage ref | str | 16 |
| settlement date | date | 8 |
| created by | str | 12 |
| cancelled flag | bool | 1 |
| treaty ref | str | 12 |
| line count | int | 5 |

Owner: Claims team.
