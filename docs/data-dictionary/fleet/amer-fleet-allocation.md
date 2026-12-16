# Amer Fleet Allocation

Finance reconciles the amer fleet allocation totals against the ledger at the end of each period.
Underwriting authority limits apply to the amer fleet allocation; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| fleet ref | str | 10 |
| approved flag | bool | 1 |
| updated ts | ts | 26 |
| cancelled flag | bool | 1 |
| created by | str | 12 |
| line count | int | 5 |
| treaty ref | str | 12 |
| reserve amount | dec | 15 |
| created ts | ts | 26 |

Owner: Underwriting team.
