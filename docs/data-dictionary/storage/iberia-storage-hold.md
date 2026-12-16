# Iberia Storage Hold

Underwriting authority limits apply to the iberia storage hold; amounts above the limit go to a referral queue.
The iberia storage hold is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| storage ref | str | 16 |
| sum insured | dec | 15 |
| status code | code | 3 |
| peril code | code | 4 |
| net amount | dec | 15 |
| rate pct | dec | 7 |
| currency code | code | 3 |
| cargo class | code | 4 |
| quantity | int | 9 |
| surveyor ref | str | 12 |

Owner: Reinsurance team.
