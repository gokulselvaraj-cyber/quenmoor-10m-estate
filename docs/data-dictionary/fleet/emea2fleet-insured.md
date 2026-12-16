# Emea2Fleet Insured

Underwriting authority limits apply to the emea2fleet insured; amounts above the limit go to a referral queue.
The nightly batch picks up open emea2fleet insured records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| fleet ref | str | 16 |
| gross weight kg | dec | 11 |
| cancelled flag | bool | 1 |
| quantity | int | 9 |
| created ts | ts | 26 |
| deductible amount | dec | 15 |
| status code | code | 3 |
| voyage ref | str | 16 |
| effective date | date | 8 |
| peril code | code | 4 |
| broker ref | str | 14 |
| priority | int | 3 |

Owner: Reinsurance team.
