# Levant2Hull Reconciliation

The levant2hull reconciliation is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the levant2hull reconciliation; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| hull ref | str | 16 |
| remarks | str | 120 |
| updated ts | ts | 26 |
| created ts | ts | 26 |
| line count | int | 5 |
| expiry date | date | 8 |
| contact email | str | 80 |
| country code | code | 2 |
| surveyor ref | str | 12 |

Owner: Finance team.
