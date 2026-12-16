# Emea1Storage Invoice

Underwriting authority limits apply to the emea1storage invoice; amounts above the limit go to a referral queue.
The emea1storage invoice is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| storage ref | str | 16 |
| updated ts | ts | 26 |
| created by | str | 12 |
| gross weight kg | dec | 11 |
| quantity | int | 9 |
| expiry date | date | 8 |
| treaty ref | str | 12 |
| country code | code | 2 |

Owner: Reinsurance team.
