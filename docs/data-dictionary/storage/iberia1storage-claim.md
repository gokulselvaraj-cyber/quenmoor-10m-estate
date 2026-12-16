# Iberia1Storage Claim

The iberia1storage claim is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the iberia1storage claim totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| storage ref | str | 10 |
| settlement date | date | 8 |
| vessel name | str | 40 |
| port of discharge | str | 5 |
| reserve amount | dec | 15 |
| cargo class | code | 4 |
| gross amount | dec | 15 |
| deductible amount | dec | 15 |
| insured name | str | 60 |

Owner: Reinsurance team.
