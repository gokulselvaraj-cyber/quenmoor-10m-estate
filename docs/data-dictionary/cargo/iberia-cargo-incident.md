# Iberia Cargo Incident

Underwriting authority limits apply to the iberia cargo incident; amounts above the limit go to a referral queue.
Finance reconciles the iberia cargo incident totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| cargo ref | str | 16 |
| lien flag | bool | 1 |
| sum insured | dec | 15 |
| deductible amount | dec | 15 |
| tax amount | dec | 13 |
| contact email | str | 80 |
| status code | code | 3 |
| peril code | code | 4 |
| remarks | str | 120 |

Owner: Underwriting team.
