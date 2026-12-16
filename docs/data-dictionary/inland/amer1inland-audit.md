# Amer1Inland Audit

Underwriting authority limits apply to the amer1inland audit; amounts above the limit go to a referral queue.
The amer1inland audit is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| inland ref | str | 12 |
| treaty ref | str | 12 |
| sum insured | dec | 15 |
| line count | int | 5 |
| broker ref | str | 14 |
| peril code | code | 4 |
| status code | code | 3 |
| net amount | dec | 15 |
| rate pct | dec | 7 |

Owner: Finance team.
