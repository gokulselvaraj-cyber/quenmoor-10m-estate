# Nordic1Broker Depot

The nordic1broker depot is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open nordic1broker depot records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| broker ref | str | 10 |
| updated ts | ts | 26 |
| rate pct | dec | 7 |
| currency code | code | 3 |
| created by | str | 12 |
| gross weight kg | dec | 11 |
| peril code | code | 4 |
| gross amount | dec | 15 |
| remarks | str | 120 |
| status code | code | 3 |

Owner: Finance team.
