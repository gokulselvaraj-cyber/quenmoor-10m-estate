# Iberia Fleet Settlement

The nightly batch picks up open iberia fleet settlement records and carries them into the bordereau extract.
Underwriting authority limits apply to the iberia fleet settlement; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| fleet ref | str | 16 |
| vessel name | str | 40 |
| gross weight kg | dec | 11 |
| insured name | str | 60 |
| country code | code | 2 |
| gross amount | dec | 15 |
| created ts | ts | 26 |
| expiry date | date | 8 |

Owner: Claims team.
