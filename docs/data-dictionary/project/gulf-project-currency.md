# Gulf Project Currency

The nightly batch picks up open gulf project currency records and carries them into the bordereau extract.
The gulf project currency is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| project ref | str | 16 |
| voyage ref | str | 16 |
| sum insured | dec | 15 |
| contact email | str | 80 |
| tax amount | dec | 13 |
| effective date | date | 8 |
| reserve amount | dec | 15 |
| country code | code | 2 |
| surveyor ref | str | 12 |

Owner: Underwriting team.
