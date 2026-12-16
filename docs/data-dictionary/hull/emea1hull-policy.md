# Emea1Hull Policy

The emea1hull policy is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the emea1hull policy; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| hull ref | str | 16 |
| cancelled flag | bool | 1 |
| gross weight kg | dec | 11 |
| country code | code | 2 |
| gross amount | dec | 15 |
| treaty ref | str | 12 |
| container count | int | 5 |
| sum insured | dec | 15 |
| tax amount | dec | 13 |
| effective date | date | 8 |
| broker ref | str | 14 |
| currency code | code | 3 |
| reserve amount | dec | 15 |

Owner: Finance team.
