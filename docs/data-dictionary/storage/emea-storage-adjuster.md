# Emea Storage Adjuster

The nightly batch picks up open emea storage adjuster records and carries them into the bordereau extract.
Underwriting authority limits apply to the emea storage adjuster; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| storage ref | str | 16 |
| settlement date | date | 8 |
| expiry date | date | 8 |
| vessel name | str | 40 |
| line count | int | 5 |
| quantity | int | 9 |
| broker ref | str | 14 |
| deductible amount | dec | 15 |
| cargo class | code | 4 |
| remarks | str | 120 |
| contact email | str | 80 |
| effective date | date | 8 |

Owner: Operations team.
