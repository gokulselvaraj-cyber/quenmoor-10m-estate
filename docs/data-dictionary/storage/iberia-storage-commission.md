# Iberia Storage Commission

The iberia storage commission is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the iberia storage commission; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| storage ref | str | 12 |
| contact email | str | 80 |
| rate pct | dec | 7 |
| port of discharge | str | 5 |
| status code | code | 3 |
| line count | int | 5 |
| quantity | int | 9 |
| created ts | ts | 26 |
| country code | code | 2 |
| settlement date | date | 8 |
| surveyor ref | str | 12 |

Owner: Operations team.
