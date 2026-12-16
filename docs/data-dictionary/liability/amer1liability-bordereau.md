# Amer1Liability Bordereau

The amer1liability bordereau is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the amer1liability bordereau; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| liability ref | str | 10 |
| net amount | dec | 15 |
| status code | code | 3 |
| rate pct | dec | 7 |
| port of loading | str | 5 |
| port of discharge | str | 5 |
| approved flag | bool | 1 |
| reserve amount | dec | 15 |

Owner: Reinsurance team.
