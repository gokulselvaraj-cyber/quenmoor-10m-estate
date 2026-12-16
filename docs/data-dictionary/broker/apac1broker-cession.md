# Apac1Broker Cession

Finance reconciles the apac1broker cession totals against the ledger at the end of each period.
The nightly batch picks up open apac1broker cession records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| broker ref | str | 16 |
| rate pct | dec | 7 |
| vessel name | str | 40 |
| updated ts | ts | 26 |
| approved flag | bool | 1 |
| country code | code | 2 |
| created by | str | 12 |
| peril code | code | 4 |
| surveyor ref | str | 12 |
| gross amount | dec | 15 |
| cargo class | code | 4 |
| container count | int | 5 |
| port of loading | str | 5 |

Owner: Finance team.
