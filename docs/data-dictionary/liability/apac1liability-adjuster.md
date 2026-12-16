# Apac1Liability Adjuster

Finance reconciles the apac1liability adjuster totals against the ledger at the end of each period.
The nightly batch picks up open apac1liability adjuster records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| liability ref | str | 10 |
| priority | int | 3 |
| settlement date | date | 8 |
| lien flag | bool | 1 |
| tax amount | dec | 13 |
| line count | int | 5 |
| approved flag | bool | 1 |
| rate pct | dec | 7 |
| contact email | str | 80 |
| created by | str | 12 |
| created ts | ts | 26 |
| reserve amount | dec | 15 |

Owner: Reinsurance team.
