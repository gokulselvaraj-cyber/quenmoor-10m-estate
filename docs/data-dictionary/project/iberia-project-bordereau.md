# Iberia Project Bordereau

The nightly batch picks up open iberia project bordereau records and carries them into the bordereau extract.
The iberia project bordereau is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| project ref | str | 10 |
| lien flag | bool | 1 |
| line count | int | 5 |
| cancelled flag | bool | 1 |
| settlement date | date | 8 |
| cargo class | code | 4 |
| insured name | str | 60 |
| effective date | date | 8 |
| quantity | int | 9 |
| remarks | str | 120 |
| country code | code | 2 |

Owner: Underwriting team.
