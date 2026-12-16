# Amer Storage Rate

Underwriting authority limits apply to the amer storage rate; amounts above the limit go to a referral queue.
The amer storage rate is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| storage ref | str | 16 |
| sum insured | dec | 15 |
| tax amount | dec | 13 |
| remarks | str | 120 |
| vessel name | str | 40 |
| effective date | date | 8 |
| quantity | int | 9 |
| updated ts | ts | 26 |
| approved flag | bool | 1 |
| broker ref | str | 14 |

Owner: Reinsurance team.
