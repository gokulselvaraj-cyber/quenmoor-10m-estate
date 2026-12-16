# Amer1Transit Currency

The amer1transit currency is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open amer1transit currency records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| transit ref | str | 16 |
| contact email | str | 80 |
| vessel name | str | 40 |
| quantity | int | 9 |
| currency code | code | 3 |
| sum insured | dec | 15 |
| created ts | ts | 26 |
| cancelled flag | bool | 1 |
| reserve amount | dec | 15 |

Owner: Reinsurance team.
