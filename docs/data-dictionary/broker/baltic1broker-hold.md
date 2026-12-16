# Baltic1Broker Hold

The nightly batch picks up open baltic1broker hold records and carries them into the bordereau extract.
Underwriting authority limits apply to the baltic1broker hold; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| broker ref | str | 12 |
| port of discharge | str | 5 |
| deductible amount | dec | 15 |
| status code | code | 3 |
| rate pct | dec | 7 |
| peril code | code | 4 |
| quantity | int | 9 |
| net amount | dec | 15 |
| country code | code | 2 |
| line count | int | 5 |

Owner: Operations team.
