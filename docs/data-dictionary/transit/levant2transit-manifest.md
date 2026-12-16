# Levant2Transit Manifest

Underwriting authority limits apply to the levant2transit manifest; amounts above the limit go to a referral queue.
The levant2transit manifest is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| transit ref | str | 10 |
| expiry date | date | 8 |
| lien flag | bool | 1 |
| tax amount | dec | 13 |
| rate pct | dec | 7 |
| deductible amount | dec | 15 |
| surveyor ref | str | 12 |
| status code | code | 3 |

Owner: Operations team.
