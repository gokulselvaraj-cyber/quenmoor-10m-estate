# Levant2Inland Depot

Finance reconciles the levant2inland depot totals against the ledger at the end of each period.
The nightly batch picks up open levant2inland depot records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| inland ref | str | 16 |
| tax amount | dec | 13 |
| settlement date | date | 8 |
| rate pct | dec | 7 |
| peril code | code | 4 |
| vessel name | str | 40 |
| status code | code | 3 |
| line count | int | 5 |

Owner: Finance team.
