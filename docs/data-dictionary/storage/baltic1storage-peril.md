# Baltic1Storage Peril

Finance reconciles the baltic1storage peril totals against the ledger at the end of each period.
Underwriting authority limits apply to the baltic1storage peril; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| storage ref | str | 12 |
| insured name | str | 60 |
| tax amount | dec | 13 |
| settlement date | date | 8 |
| quantity | int | 9 |
| net amount | dec | 15 |
| port of discharge | str | 5 |
| created ts | ts | 26 |
| port of loading | str | 5 |

Owner: Underwriting team.
