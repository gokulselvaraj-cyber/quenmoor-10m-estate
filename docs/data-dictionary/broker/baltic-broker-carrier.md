# Baltic Broker Carrier

Underwriting authority limits apply to the baltic broker carrier; amounts above the limit go to a referral queue.
The baltic broker carrier is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| broker ref | str | 12 |
| tax amount | dec | 13 |
| peril code | code | 4 |
| line count | int | 5 |
| effective date | date | 8 |
| contact email | str | 80 |
| vessel name | str | 40 |
| port of discharge | str | 5 |
| status code | code | 3 |
| priority | int | 3 |
| deductible amount | dec | 15 |
| lien flag | bool | 1 |
| country code | code | 2 |

Owner: Reinsurance team.
