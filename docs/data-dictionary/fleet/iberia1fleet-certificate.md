# Iberia1Fleet Certificate

The iberia1fleet certificate is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the iberia1fleet certificate totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| fleet ref | str | 10 |
| port of loading | str | 5 |
| line count | int | 5 |
| cargo class | code | 4 |
| cancelled flag | bool | 1 |
| sum insured | dec | 15 |
| vessel name | str | 40 |
| currency code | code | 3 |
| priority | int | 3 |

Owner: Reinsurance team.
