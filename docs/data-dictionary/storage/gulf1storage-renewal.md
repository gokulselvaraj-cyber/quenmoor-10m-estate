# Gulf1Storage Renewal

The nightly batch picks up open gulf1storage renewal records and carries them into the bordereau extract.
The gulf1storage renewal is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| storage ref | str | 12 |
| cancelled flag | bool | 1 |
| vessel name | str | 40 |
| updated ts | ts | 26 |
| net amount | dec | 15 |
| broker ref | str | 14 |
| deductible amount | dec | 15 |
| peril code | code | 4 |
| effective date | date | 8 |
| created by | str | 12 |
| cargo class | code | 4 |

Owner: Finance team.
