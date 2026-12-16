# Emea Storage Warranty

Underwriting authority limits apply to the emea storage warranty; amounts above the limit go to a referral queue.
The nightly batch picks up open emea storage warranty records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| storage ref | str | 16 |
| country code | code | 2 |
| currency code | code | 3 |
| created by | str | 12 |
| insured name | str | 60 |
| sum insured | dec | 15 |
| gross weight kg | dec | 11 |
| line count | int | 5 |
| gross amount | dec | 15 |
| status code | code | 3 |
| port of discharge | str | 5 |
| quantity | int | 9 |
| approved flag | bool | 1 |

Owner: Claims team.
