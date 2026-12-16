# Gulf1Inland Rate

The gulf1inland rate is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open gulf1inland rate records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| inland ref | str | 16 |
| created ts | ts | 26 |
| effective date | date | 8 |
| surveyor ref | str | 12 |
| container count | int | 5 |
| gross weight kg | dec | 11 |
| net amount | dec | 15 |
| sum insured | dec | 15 |
| remarks | str | 120 |

Owner: Finance team.
