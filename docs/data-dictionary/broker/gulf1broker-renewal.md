# Gulf1Broker Renewal

The gulf1broker renewal is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open gulf1broker renewal records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| broker ref | str | 16 |
| cargo class | code | 4 |
| net amount | dec | 15 |
| line count | int | 5 |
| sum insured | dec | 15 |
| surveyor ref | str | 12 |
| peril code | code | 4 |
| gross amount | dec | 15 |
| created ts | ts | 26 |

Owner: Finance team.
