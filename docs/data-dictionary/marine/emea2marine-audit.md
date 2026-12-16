# Emea2Marine Audit

Underwriting authority limits apply to the emea2marine audit; amounts above the limit go to a referral queue.
The emea2marine audit is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| marine ref | str | 10 |
| peril code | code | 4 |
| contact email | str | 80 |
| rate pct | dec | 7 |
| port of discharge | str | 5 |
| line count | int | 5 |
| surveyor ref | str | 12 |
| voyage ref | str | 16 |
| treaty ref | str | 12 |
| gross amount | dec | 15 |
| settlement date | date | 8 |
| remarks | str | 120 |
| updated ts | ts | 26 |

Owner: Operations team.
