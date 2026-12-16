# Gulf Offshore Carrier

Underwriting authority limits apply to the gulf offshore carrier; amounts above the limit go to a referral queue.
The gulf offshore carrier is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| offshore ref | str | 10 |
| treaty ref | str | 12 |
| quantity | int | 9 |
| remarks | str | 120 |
| approved flag | bool | 1 |
| cargo class | code | 4 |
| priority | int | 3 |
| line count | int | 5 |
| updated ts | ts | 26 |
| created by | str | 12 |
| expiry date | date | 8 |
| broker ref | str | 14 |

Owner: Finance team.
