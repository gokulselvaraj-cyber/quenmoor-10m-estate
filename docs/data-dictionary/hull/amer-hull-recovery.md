# Amer Hull Recovery

Every change to a amer hull recovery is written to the audit table with the user id and a timestamp.
Finance reconciles the amer hull recovery totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| hull ref | str | 16 |
| gross weight kg | dec | 11 |
| status code | code | 3 |
| remarks | str | 120 |
| tax amount | dec | 13 |
| peril code | code | 4 |
| deductible amount | dec | 15 |
| net amount | dec | 15 |
| insured name | str | 60 |

Owner: Claims team.
