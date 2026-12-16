# Nordic Storage Settlement

Underwriting authority limits apply to the nordic storage settlement; amounts above the limit go to a referral queue.
The nordic storage settlement is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| storage ref | str | 16 |
| contact email | str | 80 |
| gross amount | dec | 15 |
| line count | int | 5 |
| broker ref | str | 14 |
| tax amount | dec | 13 |
| sum insured | dec | 15 |
| settlement date | date | 8 |
| port of discharge | str | 5 |
| status code | code | 3 |
| vessel name | str | 40 |
| effective date | date | 8 |
| currency code | code | 3 |

Owner: Operations team.
