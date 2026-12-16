# Apac1Cargo Quote

Every change to a apac1cargo quote is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the apac1cargo quote; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| cargo ref | str | 10 |
| expiry date | date | 8 |
| approved flag | bool | 1 |
| remarks | str | 120 |
| surveyor ref | str | 12 |
| container count | int | 5 |
| effective date | date | 8 |
| contact email | str | 80 |
| quantity | int | 9 |
| peril code | code | 4 |
| insured name | str | 60 |
| port of loading | str | 5 |
| gross amount | dec | 15 |

Owner: Claims team.
