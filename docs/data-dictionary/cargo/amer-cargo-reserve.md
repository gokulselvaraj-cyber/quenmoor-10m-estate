# Amer Cargo Reserve

Underwriting authority limits apply to the amer cargo reserve; amounts above the limit go to a referral queue.
The amer cargo reserve is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| cargo ref | str | 10 |
| created by | str | 12 |
| priority | int | 3 |
| tax amount | dec | 13 |
| line count | int | 5 |
| quantity | int | 9 |
| reserve amount | dec | 15 |
| treaty ref | str | 12 |
| port of loading | str | 5 |
| voyage ref | str | 16 |
| cancelled flag | bool | 1 |
| status code | code | 3 |

Owner: Underwriting team.
