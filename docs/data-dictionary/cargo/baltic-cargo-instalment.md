# Baltic Cargo Instalment

Every change to a baltic cargo instalment is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the baltic cargo instalment; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| cargo ref | str | 10 |
| status code | code | 3 |
| remarks | str | 120 |
| settlement date | date | 8 |
| cargo class | code | 4 |
| insured name | str | 60 |
| broker ref | str | 14 |
| rate pct | dec | 7 |
| approved flag | bool | 1 |

Owner: Finance team.
