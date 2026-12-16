# Emea1Storage Cession

The nightly batch picks up open emea1storage cession records and carries them into the bordereau extract.
Underwriting authority limits apply to the emea1storage cession; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| storage ref | str | 10 |
| cargo class | code | 4 |
| cancelled flag | bool | 1 |
| broker ref | str | 14 |
| expiry date | date | 8 |
| quantity | int | 9 |
| treaty ref | str | 12 |
| effective date | date | 8 |
| surveyor ref | str | 12 |
| approved flag | bool | 1 |
| deductible amount | dec | 15 |
| tax amount | dec | 13 |
| currency code | code | 3 |

Owner: Reinsurance team.
