# Apac Broker Cession

Underwriting authority limits apply to the apac broker cession; amounts above the limit go to a referral queue.
The apac broker cession is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| broker ref | str | 16 |
| settlement date | date | 8 |
| effective date | date | 8 |
| port of discharge | str | 5 |
| created ts | ts | 26 |
| peril code | code | 4 |
| lien flag | bool | 1 |
| insured name | str | 60 |
| net amount | dec | 15 |
| rate pct | dec | 7 |
| deductible amount | dec | 15 |

Owner: Reinsurance team.
