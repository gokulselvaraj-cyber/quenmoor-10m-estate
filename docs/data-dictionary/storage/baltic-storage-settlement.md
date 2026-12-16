# Baltic Storage Settlement

The baltic storage settlement is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the baltic storage settlement; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| storage ref | str | 12 |
| currency code | code | 3 |
| status code | code | 3 |
| updated ts | ts | 26 |
| approved flag | bool | 1 |
| cargo class | code | 4 |
| cancelled flag | bool | 1 |
| voyage ref | str | 16 |
| gross weight kg | dec | 11 |
| country code | code | 2 |
| port of discharge | str | 5 |
| quantity | int | 9 |
| reserve amount | dec | 15 |

Owner: Underwriting team.
