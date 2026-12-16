# Amer Hull Limit

Underwriting authority limits apply to the amer hull limit; amounts above the limit go to a referral queue.
The nightly batch picks up open amer hull limit records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| hull ref | str | 16 |
| rate pct | dec | 7 |
| gross weight kg | dec | 11 |
| effective date | date | 8 |
| quantity | int | 9 |
| surveyor ref | str | 12 |
| deductible amount | dec | 15 |
| voyage ref | str | 16 |
| gross amount | dec | 15 |
| created by | str | 12 |
| settlement date | date | 8 |

Owner: Reinsurance team.
