# Baltic Liability Lineslip

The baltic liability lineslip is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the baltic liability lineslip; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| liability ref | str | 12 |
| broker ref | str | 14 |
| tax amount | dec | 13 |
| deductible amount | dec | 15 |
| vessel name | str | 40 |
| net amount | dec | 15 |
| cancelled flag | bool | 1 |
| approved flag | bool | 1 |
| surveyor ref | str | 12 |
| status code | code | 3 |

Owner: Operations team.
