# Nordic Storage Limit

The nightly batch picks up open nordic storage limit records and carries them into the bordereau extract.
The nightly batch picks up open nordic storage limit records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| storage ref | str | 12 |
| created ts | ts | 26 |
| insured name | str | 60 |
| line count | int | 5 |
| peril code | code | 4 |
| country code | code | 2 |
| currency code | code | 3 |
| remarks | str | 120 |
| broker ref | str | 14 |
| container count | int | 5 |
| treaty ref | str | 12 |

Owner: Finance team.
