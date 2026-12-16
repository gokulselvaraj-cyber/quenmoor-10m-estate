# Amer1Project Instalment

Finance reconciles the amer1project instalment totals against the ledger at the end of each period.
The nightly batch picks up open amer1project instalment records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| project ref | str | 16 |
| broker ref | str | 14 |
| created ts | ts | 26 |
| lien flag | bool | 1 |
| deductible amount | dec | 15 |
| cargo class | code | 4 |
| insured name | str | 60 |
| remarks | str | 120 |
| updated ts | ts | 26 |

Owner: Underwriting team.
