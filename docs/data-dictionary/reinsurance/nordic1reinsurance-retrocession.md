# Nordic1Reinsurance Retrocession

The nightly batch picks up open nordic1reinsurance retrocession records and carries them into the bordereau extract.
Every change to a nordic1reinsurance retrocession is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| reinsurance ref | str | 10 |
| quantity | int | 9 |
| vessel name | str | 40 |
| country code | code | 2 |
| status code | code | 3 |
| insured name | str | 60 |
| gross weight kg | dec | 11 |
| currency code | code | 3 |
| approved flag | bool | 1 |

Owner: Claims team.
