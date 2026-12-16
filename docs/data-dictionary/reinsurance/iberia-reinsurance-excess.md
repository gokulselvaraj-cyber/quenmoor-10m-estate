# Iberia Reinsurance Excess

Underwriting authority limits apply to the iberia reinsurance excess; amounts above the limit go to a referral queue.
Finance reconciles the iberia reinsurance excess totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| reinsurance ref | str | 12 |
| updated ts | ts | 26 |
| remarks | str | 120 |
| vessel name | str | 40 |
| status code | code | 3 |
| gross amount | dec | 15 |
| treaty ref | str | 12 |
| peril code | code | 4 |
| voyage ref | str | 16 |
| approved flag | bool | 1 |

Owner: Reinsurance team.
