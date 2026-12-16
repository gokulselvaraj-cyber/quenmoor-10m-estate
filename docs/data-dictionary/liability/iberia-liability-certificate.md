# Iberia Liability Certificate

Underwriting authority limits apply to the iberia liability certificate; amounts above the limit go to a referral queue.
The iberia liability certificate is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| liability ref | str | 16 |
| reserve amount | dec | 15 |
| peril code | code | 4 |
| approved flag | bool | 1 |
| cargo class | code | 4 |
| container count | int | 5 |
| treaty ref | str | 12 |
| contact email | str | 80 |
| gross amount | dec | 15 |
| tax amount | dec | 13 |
| created by | str | 12 |
| voyage ref | str | 16 |

Owner: Reinsurance team.
