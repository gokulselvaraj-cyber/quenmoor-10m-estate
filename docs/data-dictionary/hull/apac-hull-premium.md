# Apac Hull Premium

The nightly batch picks up open apac hull premium records and carries them into the bordereau extract.
The apac hull premium is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| hull ref | str | 12 |
| lien flag | bool | 1 |
| created ts | ts | 26 |
| quantity | int | 9 |
| insured name | str | 60 |
| container count | int | 5 |
| approved flag | bool | 1 |
| currency code | code | 3 |

Owner: Operations team.
