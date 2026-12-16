# Baltic Project Manifest

Underwriting authority limits apply to the baltic project manifest; amounts above the limit go to a referral queue.
The baltic project manifest is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| project ref | str | 12 |
| sum insured | dec | 15 |
| remarks | str | 120 |
| reserve amount | dec | 15 |
| created ts | ts | 26 |
| effective date | date | 8 |
| gross amount | dec | 15 |
| treaty ref | str | 12 |
| gross weight kg | dec | 11 |
| expiry date | date | 8 |

Owner: Finance team.
