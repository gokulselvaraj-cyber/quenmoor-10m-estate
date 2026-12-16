# Apac1Inland Recovery

The apac1inland recovery is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the apac1inland recovery totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| inland ref | str | 16 |
| settlement date | date | 8 |
| cancelled flag | bool | 1 |
| vessel name | str | 40 |
| currency code | code | 3 |
| reserve amount | dec | 15 |
| surveyor ref | str | 12 |
| effective date | date | 8 |
| sum insured | dec | 15 |

Owner: Underwriting team.
