# Emea Broker Commission

The emea broker commission is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the emea broker commission; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| broker ref | str | 10 |
| port of discharge | str | 5 |
| treaty ref | str | 12 |
| currency code | code | 3 |
| updated ts | ts | 26 |
| effective date | date | 8 |
| settlement date | date | 8 |
| contact email | str | 80 |

Owner: Operations team.
