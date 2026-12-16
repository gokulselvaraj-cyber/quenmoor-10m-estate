# Iberia Storage Manifest

The iberia storage manifest is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the iberia storage manifest; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| storage ref | str | 10 |
| created ts | ts | 26 |
| insured name | str | 60 |
| currency code | code | 3 |
| updated ts | ts | 26 |
| vessel name | str | 40 |
| sum insured | dec | 15 |
| tax amount | dec | 13 |
| approved flag | bool | 1 |

Owner: Underwriting team.
