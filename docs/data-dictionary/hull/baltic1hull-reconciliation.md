# Baltic1Hull Reconciliation

Underwriting authority limits apply to the baltic1hull reconciliation; amounts above the limit go to a referral queue.
The baltic1hull reconciliation is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| hull ref | str | 10 |
| cancelled flag | bool | 1 |
| contact email | str | 80 |
| updated ts | ts | 26 |
| gross weight kg | dec | 11 |
| container count | int | 5 |
| country code | code | 2 |
| deductible amount | dec | 15 |
| lien flag | bool | 1 |
| line count | int | 5 |
| insured name | str | 60 |

Owner: Underwriting team.
