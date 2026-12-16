# Amer Liability Salvage

The amer liability salvage is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the amer liability salvage; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| liability ref | str | 10 |
| cancelled flag | bool | 1 |
| created by | str | 12 |
| net amount | dec | 15 |
| quantity | int | 9 |
| voyage ref | str | 16 |
| approved flag | bool | 1 |
| peril code | code | 4 |
| rate pct | dec | 7 |
| gross weight kg | dec | 11 |
| priority | int | 3 |
| remarks | str | 120 |
| reserve amount | dec | 15 |

Owner: Claims team.
