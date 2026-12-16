# Baltic1Storage Commission

Every change to a baltic1storage commission is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the baltic1storage commission; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| storage ref | str | 10 |
| vessel name | str | 40 |
| approved flag | bool | 1 |
| deductible amount | dec | 15 |
| gross amount | dec | 15 |
| treaty ref | str | 12 |
| settlement date | date | 8 |
| effective date | date | 8 |

Owner: Finance team.
