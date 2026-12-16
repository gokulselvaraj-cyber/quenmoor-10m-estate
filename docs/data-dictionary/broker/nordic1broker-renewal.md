# Nordic1Broker Renewal

Underwriting authority limits apply to the nordic1broker renewal; amounts above the limit go to a referral queue.
The nordic1broker renewal is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| broker ref | str | 10 |
| port of loading | str | 5 |
| currency code | code | 3 |
| settlement date | date | 8 |
| vessel name | str | 40 |
| remarks | str | 120 |
| sum insured | dec | 15 |
| rate pct | dec | 7 |

Owner: Underwriting team.
