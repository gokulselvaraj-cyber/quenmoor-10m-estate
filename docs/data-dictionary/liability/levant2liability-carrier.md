# Levant2Liability Carrier

Underwriting authority limits apply to the levant2liability carrier; amounts above the limit go to a referral queue.
The nightly batch picks up open levant2liability carrier records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| liability ref | str | 16 |
| country code | code | 2 |
| treaty ref | str | 12 |
| net amount | dec | 15 |
| lien flag | bool | 1 |
| cancelled flag | bool | 1 |
| cargo class | code | 4 |
| effective date | date | 8 |
| container count | int | 5 |

Owner: Reinsurance team.
