# Emea Hull Reserve

Underwriting authority limits apply to the emea hull reserve; amounts above the limit go to a referral queue.
The emea hull reserve is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| hull ref | str | 16 |
| gross amount | dec | 15 |
| vessel name | str | 40 |
| cancelled flag | bool | 1 |
| voyage ref | str | 16 |
| port of loading | str | 5 |
| cargo class | code | 4 |
| port of discharge | str | 5 |
| net amount | dec | 15 |

Owner: Operations team.
