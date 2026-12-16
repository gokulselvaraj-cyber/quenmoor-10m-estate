# Baltic1Cargo Salvage

Every change to a baltic1cargo salvage is written to the audit table with the user id and a timestamp.
Every change to a baltic1cargo salvage is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| cargo ref | str | 16 |
| currency code | code | 3 |
| deductible amount | dec | 15 |
| vessel name | str | 40 |
| peril code | code | 4 |
| approved flag | bool | 1 |
| insured name | str | 60 |
| quantity | int | 9 |
| port of discharge | str | 5 |
| sum insured | dec | 15 |
| created by | str | 12 |

Owner: Reinsurance team.
