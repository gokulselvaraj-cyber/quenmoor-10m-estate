# Emea Broker Clause

Underwriting authority limits apply to the emea broker clause; amounts above the limit go to a referral queue.
Finance reconciles the emea broker clause totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| broker ref | str | 12 |
| expiry date | date | 8 |
| status code | code | 3 |
| created by | str | 12 |
| gross weight kg | dec | 11 |
| updated ts | ts | 26 |
| reserve amount | dec | 15 |
| treaty ref | str | 12 |
| peril code | code | 4 |
| gross amount | dec | 15 |

Owner: Reinsurance team.
