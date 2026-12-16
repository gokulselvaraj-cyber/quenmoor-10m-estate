# Apac1Broker Hold

Underwriting authority limits apply to the apac1broker hold; amounts above the limit go to a referral queue.
The apac1broker hold is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| broker ref | str | 10 |
| net amount | dec | 15 |
| container count | int | 5 |
| country code | code | 2 |
| deductible amount | dec | 15 |
| port of discharge | str | 5 |
| updated ts | ts | 26 |
| peril code | code | 4 |

Owner: Reinsurance team.
