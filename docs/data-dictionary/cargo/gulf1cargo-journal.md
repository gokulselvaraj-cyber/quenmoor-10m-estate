# Gulf1Cargo Journal

The gulf1cargo journal is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open gulf1cargo journal records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| cargo ref | str | 16 |
| expiry date | date | 8 |
| status code | code | 3 |
| gross amount | dec | 15 |
| created by | str | 12 |
| remarks | str | 120 |
| currency code | code | 3 |
| country code | code | 2 |
| reserve amount | dec | 15 |
| updated ts | ts | 26 |
| port of discharge | str | 5 |
| deductible amount | dec | 15 |

Owner: Finance team.
