# Amer Transit Reconciliation

The amer transit reconciliation is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the amer transit reconciliation; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| transit ref | str | 10 |
| vessel name | str | 40 |
| created ts | ts | 26 |
| rate pct | dec | 7 |
| currency code | code | 3 |
| cancelled flag | bool | 1 |
| treaty ref | str | 12 |
| created by | str | 12 |
| container count | int | 5 |
| lien flag | bool | 1 |
| expiry date | date | 8 |

Owner: Underwriting team.
