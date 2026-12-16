# Levant2Transit Accumulation

Underwriting authority limits apply to the levant2transit accumulation; amounts above the limit go to a referral queue.
The nightly batch picks up open levant2transit accumulation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| transit ref | str | 10 |
| approved flag | bool | 1 |
| expiry date | date | 8 |
| remarks | str | 120 |
| cancelled flag | bool | 1 |
| deductible amount | dec | 15 |
| voyage ref | str | 16 |
| currency code | code | 3 |
| settlement date | date | 8 |
| effective date | date | 8 |
| treaty ref | str | 12 |

Owner: Claims team.
