# Apac1Fleet Cession

The nightly batch picks up open apac1fleet cession records and carries them into the bordereau extract.
Finance reconciles the apac1fleet cession totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| fleet ref | str | 12 |
| country code | code | 2 |
| settlement date | date | 8 |
| priority | int | 3 |
| deductible amount | dec | 15 |
| insured name | str | 60 |
| lien flag | bool | 1 |
| created by | str | 12 |
| contact email | str | 80 |
| updated ts | ts | 26 |
| surveyor ref | str | 12 |
| approved flag | bool | 1 |

Owner: Underwriting team.
