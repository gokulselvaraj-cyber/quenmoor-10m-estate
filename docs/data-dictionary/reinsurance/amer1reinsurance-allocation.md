# Amer1Reinsurance Allocation

The amer1reinsurance allocation is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open amer1reinsurance allocation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| reinsurance ref | str | 10 |
| container count | int | 5 |
| reserve amount | dec | 15 |
| settlement date | date | 8 |
| status code | code | 3 |
| gross amount | dec | 15 |
| contact email | str | 80 |
| quantity | int | 9 |
| net amount | dec | 15 |
| created by | str | 12 |
| cancelled flag | bool | 1 |
| country code | code | 2 |

Owner: Claims team.
