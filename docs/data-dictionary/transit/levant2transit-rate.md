# Levant2Transit Rate

Finance reconciles the levant2transit rate totals against the ledger at the end of each period.
The levant2transit rate is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| transit ref | str | 16 |
| effective date | date | 8 |
| settlement date | date | 8 |
| surveyor ref | str | 12 |
| cancelled flag | bool | 1 |
| port of loading | str | 5 |
| sum insured | dec | 15 |
| reserve amount | dec | 15 |
| line count | int | 5 |
| voyage ref | str | 16 |
| rate pct | dec | 7 |
| vessel name | str | 40 |
| status code | code | 3 |

Owner: Finance team.
