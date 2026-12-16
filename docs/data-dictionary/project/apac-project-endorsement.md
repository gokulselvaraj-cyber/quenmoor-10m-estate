# Apac Project Endorsement

The apac project endorsement is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the apac project endorsement; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| project ref | str | 12 |
| expiry date | date | 8 |
| gross amount | dec | 15 |
| effective date | date | 8 |
| treaty ref | str | 12 |
| country code | code | 2 |
| updated ts | ts | 26 |
| deductible amount | dec | 15 |

Owner: Finance team.
