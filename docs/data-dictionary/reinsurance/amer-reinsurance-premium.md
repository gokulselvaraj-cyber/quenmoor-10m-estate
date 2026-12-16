# Amer Reinsurance Premium

Every change to a amer reinsurance premium is written to the audit table with the user id and a timestamp.
The amer reinsurance premium is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| reinsurance ref | str | 12 |
| quantity | int | 9 |
| lien flag | bool | 1 |
| currency code | code | 3 |
| expiry date | date | 8 |
| sum insured | dec | 15 |
| vessel name | str | 40 |
| gross weight kg | dec | 11 |
| updated ts | ts | 26 |
| tax amount | dec | 13 |
| deductible amount | dec | 15 |
| cargo class | code | 4 |
| container count | int | 5 |

Owner: Underwriting team.
