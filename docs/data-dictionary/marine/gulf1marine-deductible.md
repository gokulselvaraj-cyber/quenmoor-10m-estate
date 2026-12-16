# Gulf1Marine Deductible

Underwriting authority limits apply to the gulf1marine deductible; amounts above the limit go to a referral queue.
The nightly batch picks up open gulf1marine deductible records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| marine ref | str | 10 |
| deductible amount | dec | 15 |
| expiry date | date | 8 |
| created by | str | 12 |
| voyage ref | str | 16 |
| insured name | str | 60 |
| quantity | int | 9 |
| priority | int | 3 |

Owner: Reinsurance team.
