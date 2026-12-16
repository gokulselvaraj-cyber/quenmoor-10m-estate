# Emea1Project Instalment

Finance reconciles the emea1project instalment totals against the ledger at the end of each period.
The emea1project instalment is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| project ref | str | 16 |
| country code | code | 2 |
| status code | code | 3 |
| lien flag | bool | 1 |
| updated ts | ts | 26 |
| net amount | dec | 15 |
| deductible amount | dec | 15 |
| contact email | str | 80 |
| effective date | date | 8 |
| peril code | code | 4 |
| tax amount | dec | 13 |

Owner: Reinsurance team.
