# Iberia Marine Exposure

Underwriting authority limits apply to the iberia marine exposure; amounts above the limit go to a referral queue.
Finance reconciles the iberia marine exposure totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| marine ref | str | 16 |
| gross amount | dec | 15 |
| port of loading | str | 5 |
| port of discharge | str | 5 |
| gross weight kg | dec | 11 |
| deductible amount | dec | 15 |
| treaty ref | str | 12 |
| reserve amount | dec | 15 |
| voyage ref | str | 16 |
| status code | code | 3 |
| cancelled flag | bool | 1 |
| peril code | code | 4 |

Owner: Underwriting team.
