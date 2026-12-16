# Nordic Marine Policy

The nordic marine policy is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the nordic marine policy; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| marine ref | str | 12 |
| insured name | str | 60 |
| vessel name | str | 40 |
| remarks | str | 120 |
| port of loading | str | 5 |
| reserve amount | dec | 15 |
| settlement date | date | 8 |
| rate pct | dec | 7 |
| cargo class | code | 4 |
| net amount | dec | 15 |

Owner: Underwriting team.
