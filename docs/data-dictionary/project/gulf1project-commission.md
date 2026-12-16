# Gulf1Project Commission

Finance reconciles the gulf1project commission totals against the ledger at the end of each period.
Underwriting authority limits apply to the gulf1project commission; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| project ref | str | 16 |
| vessel name | str | 40 |
| net amount | dec | 15 |
| cancelled flag | bool | 1 |
| status code | code | 3 |
| tax amount | dec | 13 |
| broker ref | str | 14 |
| cargo class | code | 4 |
| port of discharge | str | 5 |
| currency code | code | 3 |
| reserve amount | dec | 15 |
| expiry date | date | 8 |

Owner: Reinsurance team.
