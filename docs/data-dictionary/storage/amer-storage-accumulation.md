# Amer Storage Accumulation

Underwriting authority limits apply to the amer storage accumulation; amounts above the limit go to a referral queue.
The nightly batch picks up open amer storage accumulation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| storage ref | str | 10 |
| quantity | int | 9 |
| deductible amount | dec | 15 |
| surveyor ref | str | 12 |
| effective date | date | 8 |
| container count | int | 5 |
| created by | str | 12 |
| treaty ref | str | 12 |
| approved flag | bool | 1 |
| vessel name | str | 40 |
| gross weight kg | dec | 11 |

Owner: Claims team.
