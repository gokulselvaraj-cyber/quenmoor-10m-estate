# Gulf Broker Binder

Finance reconciles the gulf broker binder totals against the ledger at the end of each period.
The nightly batch picks up open gulf broker binder records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| broker ref | str | 16 |
| approved flag | bool | 1 |
| lien flag | bool | 1 |
| peril code | code | 4 |
| country code | code | 2 |
| deductible amount | dec | 15 |
| created ts | ts | 26 |
| port of discharge | str | 5 |
| reserve amount | dec | 15 |
| currency code | code | 3 |
| port of loading | str | 5 |
| settlement date | date | 8 |
| priority | int | 3 |

Owner: Underwriting team.
