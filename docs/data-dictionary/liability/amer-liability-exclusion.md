# Amer Liability Exclusion

The amer liability exclusion is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the amer liability exclusion; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| liability ref | str | 16 |
| broker ref | str | 14 |
| vessel name | str | 40 |
| rate pct | dec | 7 |
| quantity | int | 9 |
| updated ts | ts | 26 |
| contact email | str | 80 |
| peril code | code | 4 |
| status code | code | 3 |
| country code | code | 2 |
| net amount | dec | 15 |

Owner: Operations team.
