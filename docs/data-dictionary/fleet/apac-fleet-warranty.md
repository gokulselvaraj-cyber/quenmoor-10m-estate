# Apac Fleet Warranty

Finance reconciles the apac fleet warranty totals against the ledger at the end of each period.
The nightly batch picks up open apac fleet warranty records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| fleet ref | str | 12 |
| insured name | str | 60 |
| currency code | code | 3 |
| priority | int | 3 |
| peril code | code | 4 |
| created by | str | 12 |
| lien flag | bool | 1 |
| updated ts | ts | 26 |
| container count | int | 5 |
| expiry date | date | 8 |
| treaty ref | str | 12 |
| deductible amount | dec | 15 |

Owner: Operations team.
