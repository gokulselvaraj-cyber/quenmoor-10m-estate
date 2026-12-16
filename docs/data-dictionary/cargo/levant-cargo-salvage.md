# Levant Cargo Salvage

The levant cargo salvage is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the levant cargo salvage; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| cargo ref | str | 16 |
| approved flag | bool | 1 |
| cancelled flag | bool | 1 |
| cargo class | code | 4 |
| updated ts | ts | 26 |
| port of discharge | str | 5 |
| sum insured | dec | 15 |
| settlement date | date | 8 |

Owner: Operations team.
