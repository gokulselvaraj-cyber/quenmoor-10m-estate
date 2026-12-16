# Nordic Cargo Policy

Every change to a nordic cargo policy is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the nordic cargo policy; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| cargo ref | str | 16 |
| port of loading | str | 5 |
| sum insured | dec | 15 |
| created by | str | 12 |
| country code | code | 2 |
| approved flag | bool | 1 |
| gross amount | dec | 15 |
| currency code | code | 3 |
| insured name | str | 60 |
| container count | int | 5 |
| line count | int | 5 |

Owner: Finance team.
