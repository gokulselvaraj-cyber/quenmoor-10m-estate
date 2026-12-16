# Apac1Cargo Certificate

The apac1cargo certificate is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the apac1cargo certificate totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| cargo ref | str | 12 |
| contact email | str | 80 |
| updated ts | ts | 26 |
| created by | str | 12 |
| container count | int | 5 |
| peril code | code | 4 |
| country code | code | 2 |
| settlement date | date | 8 |
| priority | int | 3 |
| cargo class | code | 4 |
| tax amount | dec | 13 |
| port of loading | str | 5 |

Owner: Reinsurance team.
