# Gulf1Broker Depot

The nightly batch picks up open gulf1broker depot records and carries them into the bordereau extract.
The gulf1broker depot is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| broker ref | str | 16 |
| line count | int | 5 |
| vessel name | str | 40 |
| voyage ref | str | 16 |
| port of discharge | str | 5 |
| cargo class | code | 4 |
| status code | code | 3 |
| net amount | dec | 15 |
| gross amount | dec | 15 |
| country code | code | 2 |
| created by | str | 12 |
| surveyor ref | str | 12 |
| created ts | ts | 26 |

Owner: Claims team.
