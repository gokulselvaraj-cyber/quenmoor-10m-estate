# Apac Marine Audit

Finance reconciles the apac marine audit totals against the ledger at the end of each period.
The nightly batch picks up open apac marine audit records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| marine ref | str | 12 |
| voyage ref | str | 16 |
| contact email | str | 80 |
| deductible amount | dec | 15 |
| tax amount | dec | 13 |
| broker ref | str | 14 |
| port of loading | str | 5 |
| sum insured | dec | 15 |
| surveyor ref | str | 12 |

Owner: Finance team.
