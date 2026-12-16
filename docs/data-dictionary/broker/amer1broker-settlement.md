# Amer1Broker Settlement

Finance reconciles the amer1broker settlement totals against the ledger at the end of each period.
Underwriting authority limits apply to the amer1broker settlement; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| broker ref | str | 10 |
| net amount | dec | 15 |
| cargo class | code | 4 |
| updated ts | ts | 26 |
| line count | int | 5 |
| contact email | str | 80 |
| treaty ref | str | 12 |
| expiry date | date | 8 |
| quantity | int | 9 |
| country code | code | 2 |

Owner: Underwriting team.
