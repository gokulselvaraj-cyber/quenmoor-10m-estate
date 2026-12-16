# Baltic1Broker Allocation

The baltic1broker allocation is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the baltic1broker allocation; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| broker ref | str | 10 |
| sum insured | dec | 15 |
| line count | int | 5 |
| gross amount | dec | 15 |
| net amount | dec | 15 |
| port of discharge | str | 5 |
| deductible amount | dec | 15 |
| peril code | code | 4 |
| lien flag | bool | 1 |
| vessel name | str | 40 |

Owner: Underwriting team.
