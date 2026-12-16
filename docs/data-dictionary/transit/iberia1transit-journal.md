# Iberia1Transit Journal

The iberia1transit journal is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the iberia1transit journal totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| transit ref | str | 10 |
| country code | code | 2 |
| deductible amount | dec | 15 |
| sum insured | dec | 15 |
| priority | int | 3 |
| surveyor ref | str | 12 |
| tax amount | dec | 13 |
| reserve amount | dec | 15 |
| port of loading | str | 5 |
| lien flag | bool | 1 |
| container count | int | 5 |
| vessel name | str | 40 |
| currency code | code | 3 |

Owner: Reinsurance team.
