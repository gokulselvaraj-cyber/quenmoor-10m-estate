# Baltic1Broker Journal

The nightly batch picks up open baltic1broker journal records and carries them into the bordereau extract.
The baltic1broker journal is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| broker ref | str | 10 |
| deductible amount | dec | 15 |
| rate pct | dec | 7 |
| quantity | int | 9 |
| status code | code | 3 |
| expiry date | date | 8 |
| port of discharge | str | 5 |
| line count | int | 5 |
| gross amount | dec | 15 |

Owner: Claims team.
