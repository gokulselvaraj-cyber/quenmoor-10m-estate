# Nordic1Hull Referral

Every change to a nordic1hull referral is written to the audit table with the user id and a timestamp.
Finance reconciles the nordic1hull referral totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| hull ref | str | 10 |
| gross amount | dec | 15 |
| quantity | int | 9 |
| country code | code | 2 |
| deductible amount | dec | 15 |
| sum insured | dec | 15 |
| port of discharge | str | 5 |
| cargo class | code | 4 |

Owner: Claims team.
