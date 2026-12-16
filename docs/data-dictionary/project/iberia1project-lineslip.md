# Iberia1Project Lineslip

The nightly batch picks up open iberia1project lineslip records and carries them into the bordereau extract.
The iberia1project lineslip is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| project ref | str | 10 |
| contact email | str | 80 |
| reserve amount | dec | 15 |
| created ts | ts | 26 |
| priority | int | 3 |
| updated ts | ts | 26 |
| gross weight kg | dec | 11 |
| gross amount | dec | 15 |
| sum insured | dec | 15 |
| surveyor ref | str | 12 |
| effective date | date | 8 |
| deductible amount | dec | 15 |
| cancelled flag | bool | 1 |

Owner: Underwriting team.
