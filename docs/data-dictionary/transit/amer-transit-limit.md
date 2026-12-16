# Amer Transit Limit

Underwriting authority limits apply to the amer transit limit; amounts above the limit go to a referral queue.
The amer transit limit is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| transit ref | str | 16 |
| net amount | dec | 15 |
| port of discharge | str | 5 |
| cancelled flag | bool | 1 |
| container count | int | 5 |
| country code | code | 2 |
| surveyor ref | str | 12 |
| tax amount | dec | 13 |

Owner: Operations team.
