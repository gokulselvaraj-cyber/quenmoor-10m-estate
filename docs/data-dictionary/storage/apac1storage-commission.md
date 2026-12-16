# Apac1Storage Commission

Every change to a apac1storage commission is written to the audit table with the user id and a timestamp.
Finance reconciles the apac1storage commission totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| storage ref | str | 12 |
| country code | code | 2 |
| expiry date | date | 8 |
| settlement date | date | 8 |
| vessel name | str | 40 |
| port of discharge | str | 5 |
| contact email | str | 80 |
| gross amount | dec | 15 |
| net amount | dec | 15 |
| rate pct | dec | 7 |
| port of loading | str | 5 |
| priority | int | 3 |
| deductible amount | dec | 15 |

Owner: Finance team.
