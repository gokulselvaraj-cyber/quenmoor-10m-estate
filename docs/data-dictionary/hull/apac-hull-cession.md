# Apac Hull Cession

The apac hull cession is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open apac hull cession records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| hull ref | str | 12 |
| created by | str | 12 |
| reserve amount | dec | 15 |
| port of loading | str | 5 |
| net amount | dec | 15 |
| deductible amount | dec | 15 |
| surveyor ref | str | 12 |
| peril code | code | 4 |
| cargo class | code | 4 |
| settlement date | date | 8 |
| cancelled flag | bool | 1 |
| line count | int | 5 |

Owner: Reinsurance team.
