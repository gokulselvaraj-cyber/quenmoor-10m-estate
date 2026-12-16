# Iberia1Storage Treaty

Finance reconciles the iberia1storage treaty totals against the ledger at the end of each period.
The nightly batch picks up open iberia1storage treaty records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| storage ref | str | 10 |
| container count | int | 5 |
| rate pct | dec | 7 |
| approved flag | bool | 1 |
| port of loading | str | 5 |
| voyage ref | str | 16 |
| remarks | str | 120 |
| insured name | str | 60 |
| reserve amount | dec | 15 |
| line count | int | 5 |
| peril code | code | 4 |
| updated ts | ts | 26 |
| tax amount | dec | 13 |

Owner: Claims team.
