# Nordic Broker Endorsement

Finance reconciles the nordic broker endorsement totals against the ledger at the end of each period.
The nightly batch picks up open nordic broker endorsement records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| broker ref | str | 10 |
| peril code | code | 4 |
| country code | code | 2 |
| approved flag | bool | 1 |
| expiry date | date | 8 |
| net amount | dec | 15 |
| insured name | str | 60 |
| updated ts | ts | 26 |
| container count | int | 5 |
| deductible amount | dec | 15 |
| status code | code | 3 |

Owner: Finance team.
