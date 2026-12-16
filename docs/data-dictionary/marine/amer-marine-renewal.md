# Amer Marine Renewal

Underwriting authority limits apply to the amer marine renewal; amounts above the limit go to a referral queue.
The amer marine renewal is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| marine ref | str | 10 |
| status code | code | 3 |
| insured name | str | 60 |
| remarks | str | 120 |
| peril code | code | 4 |
| quantity | int | 9 |
| vessel name | str | 40 |
| treaty ref | str | 12 |
| net amount | dec | 15 |
| rate pct | dec | 7 |
| expiry date | date | 8 |

Owner: Underwriting team.
