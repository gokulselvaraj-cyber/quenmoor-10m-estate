# Amer1Project Currency

Finance reconciles the amer1project currency totals against the ledger at the end of each period.
Underwriting authority limits apply to the amer1project currency; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| project ref | str | 16 |
| currency code | code | 3 |
| gross amount | dec | 15 |
| reserve amount | dec | 15 |
| expiry date | date | 8 |
| port of loading | str | 5 |
| sum insured | dec | 15 |
| approved flag | bool | 1 |
| deductible amount | dec | 15 |
| created by | str | 12 |
| port of discharge | str | 5 |
| settlement date | date | 8 |

Owner: Operations team.
