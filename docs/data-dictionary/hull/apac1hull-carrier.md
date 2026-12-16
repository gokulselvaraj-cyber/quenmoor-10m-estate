# Apac1Hull Carrier

Underwriting authority limits apply to the apac1hull carrier; amounts above the limit go to a referral queue.
Finance reconciles the apac1hull carrier totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| hull ref | str | 16 |
| gross amount | dec | 15 |
| quantity | int | 9 |
| line count | int | 5 |
| gross weight kg | dec | 11 |
| contact email | str | 80 |
| port of discharge | str | 5 |
| cancelled flag | bool | 1 |
| peril code | code | 4 |
| expiry date | date | 8 |
| deductible amount | dec | 15 |

Owner: Claims team.
