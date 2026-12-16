# Gulf Storage Claim

Every change to a gulf storage claim is written to the audit table with the user id and a timestamp.
Finance reconciles the gulf storage claim totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| storage ref | str | 10 |
| broker ref | str | 14 |
| deductible amount | dec | 15 |
| peril code | code | 4 |
| rate pct | dec | 7 |
| insured name | str | 60 |
| vessel name | str | 40 |
| cancelled flag | bool | 1 |
| status code | code | 3 |
| remarks | str | 120 |
| effective date | date | 8 |

Owner: Finance team.
