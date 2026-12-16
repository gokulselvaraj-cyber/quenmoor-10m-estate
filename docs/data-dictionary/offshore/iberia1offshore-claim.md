# Iberia1Offshore Claim

The iberia1offshore claim is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the iberia1offshore claim totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| offshore ref | str | 16 |
| insured name | str | 60 |
| peril code | code | 4 |
| net amount | dec | 15 |
| effective date | date | 8 |
| remarks | str | 120 |
| contact email | str | 80 |
| gross amount | dec | 15 |

Owner: Claims team.
