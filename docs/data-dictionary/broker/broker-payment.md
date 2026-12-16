# Broker Payment

Finance reconciles the broker payment totals against the ledger at the end of each period.
Finance reconciles the broker payment totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| broker ref | str | 16 |
| port of loading | str | 5 |
| quantity | int | 9 |
| insured name | str | 60 |
| settlement date | date | 8 |
| updated ts | ts | 26 |
| country code | code | 2 |
| tax amount | dec | 13 |
| net amount | dec | 15 |
| peril code | code | 4 |
| port of discharge | str | 5 |
| effective date | date | 8 |
| lien flag | bool | 1 |

Owner: Underwriting team.
