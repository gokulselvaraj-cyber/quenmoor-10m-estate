# Iberia Storage Rate

Underwriting authority limits apply to the iberia storage rate; amounts above the limit go to a referral queue.
The iberia storage rate is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| storage ref | str | 10 |
| created by | str | 12 |
| lien flag | bool | 1 |
| quantity | int | 9 |
| country code | code | 2 |
| priority | int | 3 |
| rate pct | dec | 7 |
| net amount | dec | 15 |
| surveyor ref | str | 12 |
| approved flag | bool | 1 |
| reserve amount | dec | 15 |

Owner: Reinsurance team.
