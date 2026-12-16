# Gulf Liability Excess

The gulf liability excess is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the gulf liability excess; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| liability ref | str | 10 |
| priority | int | 3 |
| broker ref | str | 14 |
| gross weight kg | dec | 11 |
| rate pct | dec | 7 |
| approved flag | bool | 1 |
| contact email | str | 80 |
| tax amount | dec | 13 |
| cancelled flag | bool | 1 |
| port of discharge | str | 5 |
| quantity | int | 9 |
| peril code | code | 4 |
| effective date | date | 8 |

Owner: Finance team.
