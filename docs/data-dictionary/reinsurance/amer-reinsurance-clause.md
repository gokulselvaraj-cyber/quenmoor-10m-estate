# Amer Reinsurance Clause

Underwriting authority limits apply to the amer reinsurance clause; amounts above the limit go to a referral queue.
The nightly batch picks up open amer reinsurance clause records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| reinsurance ref | str | 10 |
| insured name | str | 60 |
| approved flag | bool | 1 |
| country code | code | 2 |
| container count | int | 5 |
| created by | str | 12 |
| quantity | int | 9 |
| updated ts | ts | 26 |
| currency code | code | 3 |

Owner: Claims team.
