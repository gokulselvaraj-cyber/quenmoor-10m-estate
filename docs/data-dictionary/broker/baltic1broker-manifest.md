# Baltic1Broker Manifest

The baltic1broker manifest is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the baltic1broker manifest; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| broker ref | str | 12 |
| remarks | str | 120 |
| container count | int | 5 |
| updated ts | ts | 26 |
| sum insured | dec | 15 |
| port of loading | str | 5 |
| port of discharge | str | 5 |
| net amount | dec | 15 |
| treaty ref | str | 12 |

Owner: Underwriting team.
