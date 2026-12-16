# Gulf Liability Exposure

The gulf liability exposure is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the gulf liability exposure; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| liability ref | str | 12 |
| tax amount | dec | 13 |
| expiry date | date | 8 |
| insured name | str | 60 |
| reserve amount | dec | 15 |
| created by | str | 12 |
| deductible amount | dec | 15 |
| treaty ref | str | 12 |
| line count | int | 5 |

Owner: Underwriting team.
