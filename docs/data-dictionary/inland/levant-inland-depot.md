# Levant Inland Depot

The levant inland depot is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the levant inland depot; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| inland ref | str | 10 |
| port of discharge | str | 5 |
| rate pct | dec | 7 |
| tax amount | dec | 13 |
| insured name | str | 60 |
| sum insured | dec | 15 |
| country code | code | 2 |
| cargo class | code | 4 |
| status code | code | 3 |
| expiry date | date | 8 |
| priority | int | 3 |
| cancelled flag | bool | 1 |

Owner: Operations team.
