# Amer Offshore Quote

Every change to a amer offshore quote is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the amer offshore quote; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| offshore ref | str | 16 |
| treaty ref | str | 12 |
| line count | int | 5 |
| gross weight kg | dec | 11 |
| status code | code | 3 |
| insured name | str | 60 |
| container count | int | 5 |
| peril code | code | 4 |
| effective date | date | 8 |
| remarks | str | 120 |
| settlement date | date | 8 |
| created by | str | 12 |

Owner: Underwriting team.
