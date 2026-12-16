# Nordic Project Audit

The nightly batch picks up open nordic project audit records and carries them into the bordereau extract.
The nordic project audit is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| project ref | str | 16 |
| reserve amount | dec | 15 |
| voyage ref | str | 16 |
| surveyor ref | str | 12 |
| gross weight kg | dec | 11 |
| settlement date | date | 8 |
| contact email | str | 80 |
| sum insured | dec | 15 |

Owner: Claims team.
