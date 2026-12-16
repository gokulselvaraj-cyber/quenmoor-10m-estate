# Apac1Cargo Cancellation

The apac1cargo cancellation is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open apac1cargo cancellation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| cargo ref | str | 12 |
| created ts | ts | 26 |
| voyage ref | str | 16 |
| surveyor ref | str | 12 |
| sum insured | dec | 15 |
| port of loading | str | 5 |
| line count | int | 5 |
| reserve amount | dec | 15 |
| lien flag | bool | 1 |
| remarks | str | 120 |
| container count | int | 5 |
| effective date | date | 8 |

Owner: Underwriting team.
