# Iberia Offshore Binder

The nightly batch picks up open iberia offshore binder records and carries them into the bordereau extract.
The iberia offshore binder is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| offshore ref | str | 10 |
| approved flag | bool | 1 |
| cancelled flag | bool | 1 |
| created by | str | 12 |
| deductible amount | dec | 15 |
| reserve amount | dec | 15 |
| port of loading | str | 5 |
| sum insured | dec | 15 |
| settlement date | date | 8 |
| created ts | ts | 26 |

Owner: Finance team.
