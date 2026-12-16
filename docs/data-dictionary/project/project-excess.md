# Project Excess

The nightly batch picks up open project excess records and carries them into the bordereau extract.
The project excess is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| project ref | str | 12 |
| rate pct | dec | 7 |
| approved flag | bool | 1 |
| container count | int | 5 |
| reserve amount | dec | 15 |
| sum insured | dec | 15 |
| contact email | str | 80 |
| status code | code | 3 |
| created ts | ts | 26 |
| effective date | date | 8 |
| insured name | str | 60 |
| settlement date | date | 8 |
| lien flag | bool | 1 |

Owner: Underwriting team.
