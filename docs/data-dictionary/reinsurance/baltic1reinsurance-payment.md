# Baltic1Reinsurance Payment

Underwriting authority limits apply to the baltic1reinsurance payment; amounts above the limit go to a referral queue.
Every change to a baltic1reinsurance payment is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| reinsurance ref | str | 10 |
| cargo class | code | 4 |
| voyage ref | str | 16 |
| approved flag | bool | 1 |
| line count | int | 5 |
| effective date | date | 8 |
| tax amount | dec | 13 |
| insured name | str | 60 |
| remarks | str | 120 |
| treaty ref | str | 12 |
| updated ts | ts | 26 |
| port of loading | str | 5 |
| vessel name | str | 40 |

Owner: Claims team.
