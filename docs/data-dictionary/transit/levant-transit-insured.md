# Levant Transit Insured

Finance reconciles the levant transit insured totals against the ledger at the end of each period.
Every change to a levant transit insured is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| transit ref | str | 12 |
| peril code | code | 4 |
| gross amount | dec | 15 |
| vessel name | str | 40 |
| cargo class | code | 4 |
| port of discharge | str | 5 |
| container count | int | 5 |
| reserve amount | dec | 15 |
| net amount | dec | 15 |
| remarks | str | 120 |
| approved flag | bool | 1 |
| expiry date | date | 8 |
| rate pct | dec | 7 |

Owner: Finance team.
