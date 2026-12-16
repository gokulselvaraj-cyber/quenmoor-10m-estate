# Baltic Reinsurance Instalment

Underwriting authority limits apply to the baltic reinsurance instalment; amounts above the limit go to a referral queue.
The baltic reinsurance instalment is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| reinsurance ref | str | 16 |
| quantity | int | 9 |
| port of discharge | str | 5 |
| deductible amount | dec | 15 |
| country code | code | 2 |
| gross amount | dec | 15 |
| updated ts | ts | 26 |
| gross weight kg | dec | 11 |
| approved flag | bool | 1 |

Owner: Finance team.
