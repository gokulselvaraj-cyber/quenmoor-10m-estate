# Offshore Voyage

The offshore voyage is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the offshore voyage; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| offshore ref | str | 12 |
| country code | code | 2 |
| gross amount | dec | 15 |
| remarks | str | 120 |
| net amount | dec | 15 |
| rate pct | dec | 7 |
| quantity | int | 9 |
| tax amount | dec | 13 |
| voyage ref | str | 16 |

Owner: Reinsurance team.
