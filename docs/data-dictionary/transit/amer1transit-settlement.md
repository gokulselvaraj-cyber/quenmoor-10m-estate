# Amer1Transit Settlement

Underwriting authority limits apply to the amer1transit settlement; amounts above the limit go to a referral queue.
Finance reconciles the amer1transit settlement totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| transit ref | str | 16 |
| rate pct | dec | 7 |
| status code | code | 3 |
| treaty ref | str | 12 |
| container count | int | 5 |
| gross amount | dec | 15 |
| surveyor ref | str | 12 |
| gross weight kg | dec | 11 |
| contact email | str | 80 |
| created ts | ts | 26 |
| effective date | date | 8 |
| net amount | dec | 15 |

Owner: Underwriting team.
