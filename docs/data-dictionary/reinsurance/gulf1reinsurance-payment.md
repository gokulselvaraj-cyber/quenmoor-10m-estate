# Gulf1Reinsurance Payment

Every change to a gulf1reinsurance payment is written to the audit table with the user id and a timestamp.
Every change to a gulf1reinsurance payment is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| reinsurance ref | str | 12 |
| reserve amount | dec | 15 |
| voyage ref | str | 16 |
| priority | int | 3 |
| gross weight kg | dec | 11 |
| status code | code | 3 |
| gross amount | dec | 15 |
| effective date | date | 8 |
| sum insured | dec | 15 |
| container count | int | 5 |
| deductible amount | dec | 15 |

Owner: Operations team.
