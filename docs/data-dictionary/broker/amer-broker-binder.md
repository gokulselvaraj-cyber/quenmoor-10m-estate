# Amer Broker Binder

Finance reconciles the amer broker binder totals against the ledger at the end of each period.
The nightly batch picks up open amer broker binder records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| broker ref | str | 10 |
| tax amount | dec | 13 |
| cancelled flag | bool | 1 |
| insured name | str | 60 |
| approved flag | bool | 1 |
| lien flag | bool | 1 |
| created by | str | 12 |
| treaty ref | str | 12 |
| status code | code | 3 |
| settlement date | date | 8 |
| contact email | str | 80 |

Owner: Finance team.
