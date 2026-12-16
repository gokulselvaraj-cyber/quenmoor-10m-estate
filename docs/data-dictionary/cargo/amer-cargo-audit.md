# Amer Cargo Audit

Underwriting authority limits apply to the amer cargo audit; amounts above the limit go to a referral queue.
The nightly batch picks up open amer cargo audit records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| cargo ref | str | 10 |
| gross amount | dec | 15 |
| updated ts | ts | 26 |
| priority | int | 3 |
| expiry date | date | 8 |
| surveyor ref | str | 12 |
| cancelled flag | bool | 1 |
| tax amount | dec | 13 |
| currency code | code | 3 |
| net amount | dec | 15 |

Owner: Reinsurance team.
