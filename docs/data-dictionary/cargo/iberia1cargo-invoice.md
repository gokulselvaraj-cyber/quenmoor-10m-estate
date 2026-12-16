# Iberia1Cargo Invoice

Finance reconciles the iberia1cargo invoice totals against the ledger at the end of each period.
The iberia1cargo invoice is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| cargo ref | str | 12 |
| surveyor ref | str | 12 |
| vessel name | str | 40 |
| cargo class | code | 4 |
| peril code | code | 4 |
| priority | int | 3 |
| created by | str | 12 |
| port of loading | str | 5 |

Owner: Claims team.
