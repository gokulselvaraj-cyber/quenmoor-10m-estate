# Gulf1Marine Statement

The nightly batch picks up open gulf1marine statement records and carries them into the bordereau extract.
Finance reconciles the gulf1marine statement totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| marine ref | str | 10 |
| updated ts | ts | 26 |
| port of loading | str | 5 |
| settlement date | date | 8 |
| lien flag | bool | 1 |
| rate pct | dec | 7 |
| broker ref | str | 14 |
| cargo class | code | 4 |
| contact email | str | 80 |
| effective date | date | 8 |
| tax amount | dec | 13 |
| currency code | code | 3 |
| quantity | int | 9 |

Owner: Finance team.
