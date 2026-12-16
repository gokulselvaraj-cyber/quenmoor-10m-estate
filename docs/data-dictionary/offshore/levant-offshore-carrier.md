# Levant Offshore Carrier

Underwriting authority limits apply to the levant offshore carrier; amounts above the limit go to a referral queue.
The levant offshore carrier is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| offshore ref | str | 12 |
| surveyor ref | str | 12 |
| port of loading | str | 5 |
| remarks | str | 120 |
| cancelled flag | bool | 1 |
| expiry date | date | 8 |
| treaty ref | str | 12 |
| vessel name | str | 40 |
| rate pct | dec | 7 |

Owner: Operations team.
