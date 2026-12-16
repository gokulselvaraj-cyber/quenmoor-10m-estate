# Gulf1Broker Quote

Every change to a gulf1broker quote is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the gulf1broker quote; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| broker ref | str | 16 |
| container count | int | 5 |
| deductible amount | dec | 15 |
| rate pct | dec | 7 |
| line count | int | 5 |
| gross amount | dec | 15 |
| insured name | str | 60 |
| remarks | str | 120 |
| treaty ref | str | 12 |

Owner: Finance team.
