# Amer Fleet Invoice

Underwriting authority limits apply to the amer fleet invoice; amounts above the limit go to a referral queue.
The amer fleet invoice is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| fleet ref | str | 12 |
| created ts | ts | 26 |
| settlement date | date | 8 |
| insured name | str | 60 |
| effective date | date | 8 |
| broker ref | str | 14 |
| line count | int | 5 |
| expiry date | date | 8 |
| deductible amount | dec | 15 |
| net amount | dec | 15 |

Owner: Reinsurance team.
