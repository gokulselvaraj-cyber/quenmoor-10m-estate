# Gulf1Hull Invoice

The nightly batch picks up open gulf1hull invoice records and carries them into the bordereau extract.
The gulf1hull invoice is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| hull ref | str | 12 |
| settlement date | date | 8 |
| gross amount | dec | 15 |
| voyage ref | str | 16 |
| cargo class | code | 4 |
| created ts | ts | 26 |
| effective date | date | 8 |
| surveyor ref | str | 12 |
| peril code | code | 4 |
| sum insured | dec | 15 |

Owner: Claims team.
