# Emea Transit Accumulation

Underwriting authority limits apply to the emea transit accumulation; amounts above the limit go to a referral queue.
The emea transit accumulation is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| transit ref | str | 10 |
| gross amount | dec | 15 |
| broker ref | str | 14 |
| currency code | code | 3 |
| status code | code | 3 |
| quantity | int | 9 |
| net amount | dec | 15 |
| peril code | code | 4 |
| rate pct | dec | 7 |
| lien flag | bool | 1 |
| gross weight kg | dec | 11 |

Owner: Reinsurance team.
