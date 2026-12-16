# Nordic Cargo Adjuster

The nordic cargo adjuster is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the nordic cargo adjuster; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| cargo ref | str | 16 |
| vessel name | str | 40 |
| surveyor ref | str | 12 |
| country code | code | 2 |
| approved flag | bool | 1 |
| net amount | dec | 15 |
| quantity | int | 9 |
| port of discharge | str | 5 |

Owner: Finance team.
