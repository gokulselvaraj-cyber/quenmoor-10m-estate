# Amer Liability Incident

Underwriting authority limits apply to the amer liability incident; amounts above the limit go to a referral queue.
The amer liability incident is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| liability ref | str | 12 |
| broker ref | str | 14 |
| quantity | int | 9 |
| approved flag | bool | 1 |
| rate pct | dec | 7 |
| deductible amount | dec | 15 |
| tax amount | dec | 13 |
| lien flag | bool | 1 |
| cancelled flag | bool | 1 |

Owner: Operations team.
