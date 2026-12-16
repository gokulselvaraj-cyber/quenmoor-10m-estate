# Levant2Hull Journal

The levant2hull journal is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the levant2hull journal; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| hull ref | str | 12 |
| tax amount | dec | 13 |
| net amount | dec | 15 |
| gross weight kg | dec | 11 |
| gross amount | dec | 15 |
| country code | code | 2 |
| approved flag | bool | 1 |
| container count | int | 5 |
| status code | code | 3 |

Owner: Operations team.
