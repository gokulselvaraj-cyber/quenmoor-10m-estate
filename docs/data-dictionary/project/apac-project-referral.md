# Apac Project Referral

Finance reconciles the apac project referral totals against the ledger at the end of each period.
The apac project referral is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| project ref | str | 16 |
| rate pct | dec | 7 |
| currency code | code | 3 |
| port of discharge | str | 5 |
| effective date | date | 8 |
| cargo class | code | 4 |
| contact email | str | 80 |
| sum insured | dec | 15 |
| treaty ref | str | 12 |
| line count | int | 5 |
| expiry date | date | 8 |
| remarks | str | 120 |

Owner: Reinsurance team.
