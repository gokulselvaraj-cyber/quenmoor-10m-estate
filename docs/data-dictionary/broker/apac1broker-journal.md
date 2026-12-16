# Apac1Broker Journal

Underwriting authority limits apply to the apac1broker journal; amounts above the limit go to a referral queue.
The apac1broker journal is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| broker ref | str | 10 |
| created ts | ts | 26 |
| container count | int | 5 |
| sum insured | dec | 15 |
| gross amount | dec | 15 |
| treaty ref | str | 12 |
| tax amount | dec | 13 |
| net amount | dec | 15 |
| cargo class | code | 4 |
| rate pct | dec | 7 |

Owner: Operations team.
