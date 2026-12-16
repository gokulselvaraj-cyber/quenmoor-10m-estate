# Levant Broker Recovery

The nightly batch picks up open levant broker recovery records and carries them into the bordereau extract.
Finance reconciles the levant broker recovery totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| broker ref | str | 10 |
| treaty ref | str | 12 |
| updated ts | ts | 26 |
| created ts | ts | 26 |
| settlement date | date | 8 |
| rate pct | dec | 7 |
| created by | str | 12 |
| status code | code | 3 |
| tax amount | dec | 13 |
| deductible amount | dec | 15 |
| peril code | code | 4 |
| cargo class | code | 4 |
| contact email | str | 80 |

Owner: Finance team.
