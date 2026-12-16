# Baltic Reinsurance Quote

Finance reconciles the baltic reinsurance quote totals against the ledger at the end of each period.
Underwriting authority limits apply to the baltic reinsurance quote; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| reinsurance ref | str | 16 |
| gross amount | dec | 15 |
| insured name | str | 60 |
| voyage ref | str | 16 |
| vessel name | str | 40 |
| country code | code | 2 |
| created by | str | 12 |
| line count | int | 5 |
| port of discharge | str | 5 |
| settlement date | date | 8 |
| contact email | str | 80 |
| sum insured | dec | 15 |
| approved flag | bool | 1 |

Owner: Finance team.
