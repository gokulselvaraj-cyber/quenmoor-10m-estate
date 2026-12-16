# Nordic1Cargo Allocation

Underwriting authority limits apply to the nordic1cargo allocation; amounts above the limit go to a referral queue.
The nightly batch picks up open nordic1cargo allocation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| cargo ref | str | 10 |
| container count | int | 5 |
| created by | str | 12 |
| line count | int | 5 |
| voyage ref | str | 16 |
| lien flag | bool | 1 |
| created ts | ts | 26 |
| port of discharge | str | 5 |

Owner: Underwriting team.
