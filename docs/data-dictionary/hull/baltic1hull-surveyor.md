# Baltic1Hull Surveyor

The nightly batch picks up open baltic1hull surveyor records and carries them into the bordereau extract.
The baltic1hull surveyor is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| hull ref | str | 12 |
| contact email | str | 80 |
| insured name | str | 60 |
| created by | str | 12 |
| tax amount | dec | 13 |
| net amount | dec | 15 |
| effective date | date | 8 |
| expiry date | date | 8 |
| gross weight kg | dec | 11 |
| port of loading | str | 5 |
| voyage ref | str | 16 |
| settlement date | date | 8 |

Owner: Reinsurance team.
