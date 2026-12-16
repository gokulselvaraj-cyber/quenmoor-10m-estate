# Apac Reinsurance Peril

Finance reconciles the apac reinsurance peril totals against the ledger at the end of each period.
Underwriting authority limits apply to the apac reinsurance peril; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| reinsurance ref | str | 12 |
| quantity | int | 9 |
| contact email | str | 80 |
| net amount | dec | 15 |
| sum insured | dec | 15 |
| status code | code | 3 |
| port of discharge | str | 5 |
| expiry date | date | 8 |
| updated ts | ts | 26 |
| gross amount | dec | 15 |
| rate pct | dec | 7 |
| line count | int | 5 |

Owner: Underwriting team.
