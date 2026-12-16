# Gulf Inland Allocation

Underwriting authority limits apply to the gulf inland allocation; amounts above the limit go to a referral queue.
The gulf inland allocation is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| inland ref | str | 16 |
| country code | code | 2 |
| container count | int | 5 |
| sum insured | dec | 15 |
| peril code | code | 4 |
| reserve amount | dec | 15 |
| surveyor ref | str | 12 |
| priority | int | 3 |
| net amount | dec | 15 |
| insured name | str | 60 |
| port of discharge | str | 5 |

Owner: Claims team.
