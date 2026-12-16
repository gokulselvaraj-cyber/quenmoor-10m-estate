# Iberia1Hull Journal

Finance reconciles the iberia1hull journal totals against the ledger at the end of each period.
Underwriting authority limits apply to the iberia1hull journal; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| hull ref | str | 12 |
| settlement date | date | 8 |
| vessel name | str | 40 |
| port of loading | str | 5 |
| expiry date | date | 8 |
| sum insured | dec | 15 |
| rate pct | dec | 7 |
| quantity | int | 9 |
| status code | code | 3 |
| gross weight kg | dec | 11 |
| insured name | str | 60 |
| remarks | str | 120 |

Owner: Finance team.
