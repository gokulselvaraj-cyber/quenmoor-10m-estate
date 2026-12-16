# Iberia Storage Premium

The iberia storage premium is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the iberia storage premium; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| storage ref | str | 12 |
| insured name | str | 60 |
| updated ts | ts | 26 |
| port of loading | str | 5 |
| net amount | dec | 15 |
| line count | int | 5 |
| rate pct | dec | 7 |
| reserve amount | dec | 15 |
| deductible amount | dec | 15 |
| treaty ref | str | 12 |
| container count | int | 5 |
| sum insured | dec | 15 |

Owner: Underwriting team.
