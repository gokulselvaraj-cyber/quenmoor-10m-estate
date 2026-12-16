# Baltic1Inland Slip

Finance reconciles the baltic1inland slip totals against the ledger at the end of each period.
Underwriting authority limits apply to the baltic1inland slip; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| inland ref | str | 12 |
| gross amount | dec | 15 |
| port of discharge | str | 5 |
| country code | code | 2 |
| container count | int | 5 |
| quantity | int | 9 |
| sum insured | dec | 15 |
| currency code | code | 3 |
| approved flag | bool | 1 |
| tax amount | dec | 13 |
| surveyor ref | str | 12 |
| created ts | ts | 26 |
| peril code | code | 4 |

Owner: Finance team.
