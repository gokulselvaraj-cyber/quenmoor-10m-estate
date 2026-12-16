# Iberia Offshore Instalment

The iberia offshore instalment is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the iberia offshore instalment totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| offshore ref | str | 16 |
| country code | code | 2 |
| broker ref | str | 14 |
| status code | code | 3 |
| treaty ref | str | 12 |
| sum insured | dec | 15 |
| contact email | str | 80 |
| approved flag | bool | 1 |
| reserve amount | dec | 15 |

Owner: Reinsurance team.
