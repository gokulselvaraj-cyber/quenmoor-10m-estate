# Apac1Marine Insured

Underwriting authority limits apply to the apac1marine insured; amounts above the limit go to a referral queue.
The nightly batch picks up open apac1marine insured records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| marine ref | str | 16 |
| effective date | date | 8 |
| sum insured | dec | 15 |
| deductible amount | dec | 15 |
| peril code | code | 4 |
| lien flag | bool | 1 |
| quantity | int | 9 |
| voyage ref | str | 16 |
| created ts | ts | 26 |
| net amount | dec | 15 |

Owner: Underwriting team.
