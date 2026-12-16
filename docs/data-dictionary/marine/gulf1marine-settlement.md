# Gulf1Marine Settlement

Underwriting authority limits apply to the gulf1marine settlement; amounts above the limit go to a referral queue.
The gulf1marine settlement is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| marine ref | str | 10 |
| gross amount | dec | 15 |
| rate pct | dec | 7 |
| treaty ref | str | 12 |
| port of loading | str | 5 |
| insured name | str | 60 |
| remarks | str | 120 |
| vessel name | str | 40 |
| container count | int | 5 |
| tax amount | dec | 13 |

Owner: Underwriting team.
