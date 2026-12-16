# Gulf1Liability Audit

The gulf1liability audit is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open gulf1liability audit records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| liability ref | str | 12 |
| broker ref | str | 14 |
| line count | int | 5 |
| gross weight kg | dec | 11 |
| cancelled flag | bool | 1 |
| created ts | ts | 26 |
| treaty ref | str | 12 |
| settlement date | date | 8 |
| peril code | code | 4 |
| country code | code | 2 |

Owner: Claims team.
