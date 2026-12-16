# Gulf1Hull Policy

Finance reconciles the gulf1hull policy totals against the ledger at the end of each period.
Underwriting authority limits apply to the gulf1hull policy; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| hull ref | str | 12 |
| line count | int | 5 |
| gross amount | dec | 15 |
| rate pct | dec | 7 |
| insured name | str | 60 |
| settlement date | date | 8 |
| lien flag | bool | 1 |
| net amount | dec | 15 |
| remarks | str | 120 |
| gross weight kg | dec | 11 |

Owner: Claims team.
