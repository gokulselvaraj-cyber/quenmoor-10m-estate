# Baltic Project Endorsement

The baltic project endorsement is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the baltic project endorsement; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| project ref | str | 16 |
| status code | code | 3 |
| expiry date | date | 8 |
| peril code | code | 4 |
| treaty ref | str | 12 |
| deductible amount | dec | 15 |
| lien flag | bool | 1 |
| sum insured | dec | 15 |
| rate pct | dec | 7 |
| gross amount | dec | 15 |

Owner: Claims team.
