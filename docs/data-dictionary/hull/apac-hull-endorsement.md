# Apac Hull Endorsement

The nightly batch picks up open apac hull endorsement records and carries them into the bordereau extract.
The apac hull endorsement is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| hull ref | str | 16 |
| rate pct | dec | 7 |
| reserve amount | dec | 15 |
| surveyor ref | str | 12 |
| contact email | str | 80 |
| currency code | code | 3 |
| cargo class | code | 4 |
| settlement date | date | 8 |
| container count | int | 5 |
| net amount | dec | 15 |
| treaty ref | str | 12 |
| gross weight kg | dec | 11 |
| approved flag | bool | 1 |

Owner: Reinsurance team.
