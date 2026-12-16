# Marine Document

The marine document is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the marine document; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| marine ref | str | 10 |
| contact email | str | 80 |
| gross weight kg | dec | 11 |
| cargo class | code | 4 |
| gross amount | dec | 15 |
| container count | int | 5 |
| approved flag | bool | 1 |
| remarks | str | 120 |
| country code | code | 2 |
| expiry date | date | 8 |

Owner: Claims team.
