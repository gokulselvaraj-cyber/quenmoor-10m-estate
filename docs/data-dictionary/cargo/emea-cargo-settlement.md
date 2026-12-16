# Emea Cargo Settlement

The nightly batch picks up open emea cargo settlement records and carries them into the bordereau extract.
The nightly batch picks up open emea cargo settlement records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| cargo ref | str | 12 |
| gross weight kg | dec | 11 |
| expiry date | date | 8 |
| cancelled flag | bool | 1 |
| status code | code | 3 |
| port of discharge | str | 5 |
| contact email | str | 80 |
| gross amount | dec | 15 |
| created ts | ts | 26 |
| currency code | code | 3 |
| deductible amount | dec | 15 |
| insured name | str | 60 |
| cargo class | code | 4 |

Owner: Claims team.
