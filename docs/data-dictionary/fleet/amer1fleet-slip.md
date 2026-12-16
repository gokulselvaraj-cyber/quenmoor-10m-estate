# Amer1Fleet Slip

Finance reconciles the amer1fleet slip totals against the ledger at the end of each period.
Every change to a amer1fleet slip is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| fleet ref | str | 10 |
| deductible amount | dec | 15 |
| expiry date | date | 8 |
| gross weight kg | dec | 11 |
| sum insured | dec | 15 |
| vessel name | str | 40 |
| quantity | int | 9 |
| remarks | str | 120 |
| status code | code | 3 |
| rate pct | dec | 7 |

Owner: Reinsurance team.
