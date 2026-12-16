# Emea1Cargo Accumulation

The nightly batch picks up open emea1cargo accumulation records and carries them into the bordereau extract.
Underwriting authority limits apply to the emea1cargo accumulation; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| cargo ref | str | 12 |
| cargo class | code | 4 |
| deductible amount | dec | 15 |
| cancelled flag | bool | 1 |
| lien flag | bool | 1 |
| container count | int | 5 |
| currency code | code | 3 |
| surveyor ref | str | 12 |
| treaty ref | str | 12 |
| gross weight kg | dec | 11 |
| port of loading | str | 5 |
| tax amount | dec | 13 |

Owner: Reinsurance team.
