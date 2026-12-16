# Levant Hull Treaty

Finance reconciles the levant hull treaty totals against the ledger at the end of each period.
The nightly batch picks up open levant hull treaty records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| hull ref | str | 12 |
| port of loading | str | 5 |
| treaty ref | str | 12 |
| quantity | int | 9 |
| updated ts | ts | 26 |
| rate pct | dec | 7 |
| priority | int | 3 |
| country code | code | 2 |
| peril code | code | 4 |

Owner: Finance team.
