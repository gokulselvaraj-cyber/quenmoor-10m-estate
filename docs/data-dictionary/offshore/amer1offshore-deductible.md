# Amer1Offshore Deductible

The nightly batch picks up open amer1offshore deductible records and carries them into the bordereau extract.
Underwriting authority limits apply to the amer1offshore deductible; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| offshore ref | str | 12 |
| quantity | int | 9 |
| effective date | date | 8 |
| created by | str | 12 |
| net amount | dec | 15 |
| tax amount | dec | 13 |
| priority | int | 3 |
| surveyor ref | str | 12 |

Owner: Reinsurance team.
