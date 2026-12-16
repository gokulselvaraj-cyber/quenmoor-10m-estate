# Apac Hull Payment

The apac hull payment is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open apac hull payment records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| hull ref | str | 12 |
| lien flag | bool | 1 |
| cancelled flag | bool | 1 |
| net amount | dec | 15 |
| deductible amount | dec | 15 |
| updated ts | ts | 26 |
| container count | int | 5 |
| country code | code | 2 |
| approved flag | bool | 1 |
| priority | int | 3 |

Owner: Finance team.
