# Baltic Cargo Cancellation

Every change to a baltic cargo cancellation is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the baltic cargo cancellation; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| cargo ref | str | 12 |
| broker ref | str | 14 |
| lien flag | bool | 1 |
| insured name | str | 60 |
| currency code | code | 3 |
| approved flag | bool | 1 |
| cargo class | code | 4 |
| effective date | date | 8 |
| container count | int | 5 |
| quantity | int | 9 |
| vessel name | str | 40 |
| port of loading | str | 5 |

Owner: Finance team.
