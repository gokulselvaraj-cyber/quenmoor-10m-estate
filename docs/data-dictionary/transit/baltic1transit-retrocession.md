# Baltic1Transit Retrocession

Underwriting authority limits apply to the baltic1transit retrocession; amounts above the limit go to a referral queue.
The nightly batch picks up open baltic1transit retrocession records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| transit ref | str | 10 |
| surveyor ref | str | 12 |
| approved flag | bool | 1 |
| broker ref | str | 14 |
| rate pct | dec | 7 |
| tax amount | dec | 13 |
| country code | code | 2 |
| effective date | date | 8 |
| treaty ref | str | 12 |
| deductible amount | dec | 15 |

Owner: Reinsurance team.
