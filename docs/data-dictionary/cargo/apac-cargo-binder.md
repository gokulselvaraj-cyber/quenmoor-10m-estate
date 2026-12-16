# Apac Cargo Binder

The apac cargo binder is created when the broker binds cover and is closed once the final settlement is posted.
The apac cargo binder is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| cargo ref | str | 12 |
| created by | str | 12 |
| contact email | str | 80 |
| quantity | int | 9 |
| gross amount | dec | 15 |
| insured name | str | 60 |
| lien flag | bool | 1 |
| updated ts | ts | 26 |
| currency code | code | 3 |
| gross weight kg | dec | 11 |
| container count | int | 5 |

Owner: Underwriting team.
