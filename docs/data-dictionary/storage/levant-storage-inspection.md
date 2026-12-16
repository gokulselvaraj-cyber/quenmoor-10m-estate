# Levant Storage Inspection

Underwriting authority limits apply to the levant storage inspection; amounts above the limit go to a referral queue.
The levant storage inspection is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| storage ref | str | 12 |
| cancelled flag | bool | 1 |
| contact email | str | 80 |
| gross amount | dec | 15 |
| currency code | code | 3 |
| quantity | int | 9 |
| cargo class | code | 4 |
| country code | code | 2 |
| gross weight kg | dec | 11 |
| expiry date | date | 8 |
| port of loading | str | 5 |

Owner: Reinsurance team.
