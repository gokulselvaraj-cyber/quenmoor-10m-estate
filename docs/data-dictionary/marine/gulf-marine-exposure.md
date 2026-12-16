# Gulf Marine Exposure

The gulf marine exposure is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the gulf marine exposure; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| marine ref | str | 12 |
| expiry date | date | 8 |
| rate pct | dec | 7 |
| quantity | int | 9 |
| broker ref | str | 14 |
| currency code | code | 3 |
| deductible amount | dec | 15 |
| insured name | str | 60 |
| contact email | str | 80 |
| net amount | dec | 15 |

Owner: Reinsurance team.
