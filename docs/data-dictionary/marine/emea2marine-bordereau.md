# Emea2Marine Bordereau

Underwriting authority limits apply to the emea2marine bordereau; amounts above the limit go to a referral queue.
The emea2marine bordereau is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| marine ref | str | 12 |
| cancelled flag | bool | 1 |
| currency code | code | 3 |
| reserve amount | dec | 15 |
| settlement date | date | 8 |
| priority | int | 3 |
| remarks | str | 120 |
| port of loading | str | 5 |
| treaty ref | str | 12 |
| broker ref | str | 14 |

Owner: Underwriting team.
