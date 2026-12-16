# Levant Reinsurance Payment

The nightly batch picks up open levant reinsurance payment records and carries them into the bordereau extract.
Every change to a levant reinsurance payment is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| reinsurance ref | str | 16 |
| tax amount | dec | 13 |
| port of discharge | str | 5 |
| net amount | dec | 15 |
| currency code | code | 3 |
| status code | code | 3 |
| vessel name | str | 40 |
| voyage ref | str | 16 |
| gross amount | dec | 15 |
| insured name | str | 60 |
| sum insured | dec | 15 |
| deductible amount | dec | 15 |

Owner: Operations team.
