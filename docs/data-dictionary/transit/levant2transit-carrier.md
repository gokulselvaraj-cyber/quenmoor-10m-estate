# Levant2Transit Carrier

Underwriting authority limits apply to the levant2transit carrier; amounts above the limit go to a referral queue.
The levant2transit carrier is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| transit ref | str | 12 |
| reserve amount | dec | 15 |
| container count | int | 5 |
| surveyor ref | str | 12 |
| cancelled flag | bool | 1 |
| cargo class | code | 4 |
| port of loading | str | 5 |
| vessel name | str | 40 |

Owner: Finance team.
