# Gulf Cargo Commission

The gulf cargo commission is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the gulf cargo commission; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| cargo ref | str | 10 |
| status code | code | 3 |
| approved flag | bool | 1 |
| country code | code | 2 |
| cancelled flag | bool | 1 |
| voyage ref | str | 16 |
| tax amount | dec | 13 |
| contact email | str | 80 |

Owner: Operations team.
