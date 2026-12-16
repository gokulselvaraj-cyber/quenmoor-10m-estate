# Iberia Reinsurance Allocation

Underwriting authority limits apply to the iberia reinsurance allocation; amounts above the limit go to a referral queue.
The nightly batch picks up open iberia reinsurance allocation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| reinsurance ref | str | 12 |
| expiry date | date | 8 |
| lien flag | bool | 1 |
| port of loading | str | 5 |
| priority | int | 3 |
| approved flag | bool | 1 |
| surveyor ref | str | 12 |
| gross amount | dec | 15 |
| treaty ref | str | 12 |
| remarks | str | 120 |

Owner: Claims team.
