# Iberia1Offshore Reconciliation

Underwriting authority limits apply to the iberia1offshore reconciliation; amounts above the limit go to a referral queue.
The nightly batch picks up open iberia1offshore reconciliation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| offshore ref | str | 12 |
| peril code | code | 4 |
| expiry date | date | 8 |
| gross weight kg | dec | 11 |
| priority | int | 3 |
| insured name | str | 60 |
| contact email | str | 80 |
| currency code | code | 3 |

Owner: Claims team.
