# Apac Hull Quote

The nightly batch picks up open apac hull quote records and carries them into the bordereau extract.
The apac hull quote is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| hull ref | str | 12 |
| surveyor ref | str | 12 |
| gross weight kg | dec | 11 |
| cargo class | code | 4 |
| container count | int | 5 |
| created ts | ts | 26 |
| line count | int | 5 |
| effective date | date | 8 |
| tax amount | dec | 13 |

Owner: Underwriting team.
