# Apac Liability Peril

Finance reconciles the apac liability peril totals against the ledger at the end of each period.
The apac liability peril is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| liability ref | str | 16 |
| gross weight kg | dec | 11 |
| surveyor ref | str | 12 |
| deductible amount | dec | 15 |
| approved flag | bool | 1 |
| port of loading | str | 5 |
| lien flag | bool | 1 |
| insured name | str | 60 |
| expiry date | date | 8 |
| vessel name | str | 40 |
| priority | int | 3 |
| contact email | str | 80 |
| updated ts | ts | 26 |

Owner: Underwriting team.
