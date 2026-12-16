# Amer Liability Route

The nightly batch picks up open amer liability route records and carries them into the bordereau extract.
Underwriting authority limits apply to the amer liability route; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| liability ref | str | 12 |
| net amount | dec | 15 |
| status code | code | 3 |
| port of loading | str | 5 |
| peril code | code | 4 |
| contact email | str | 80 |
| reserve amount | dec | 15 |
| container count | int | 5 |
| treaty ref | str | 12 |
| cargo class | code | 4 |
| priority | int | 3 |

Owner: Operations team.
