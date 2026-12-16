# Emea Broker Limit

Underwriting authority limits apply to the emea broker limit; amounts above the limit go to a referral queue.
Finance reconciles the emea broker limit totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| broker ref | str | 16 |
| vessel name | str | 40 |
| container count | int | 5 |
| treaty ref | str | 12 |
| status code | code | 3 |
| gross amount | dec | 15 |
| quantity | int | 9 |
| created ts | ts | 26 |
| approved flag | bool | 1 |
| settlement date | date | 8 |
| net amount | dec | 15 |
| cancelled flag | bool | 1 |

Owner: Reinsurance team.
