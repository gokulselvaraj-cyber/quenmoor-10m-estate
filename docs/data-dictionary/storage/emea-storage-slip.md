# Emea Storage Slip

Underwriting authority limits apply to the emea storage slip; amounts above the limit go to a referral queue.
Underwriting authority limits apply to the emea storage slip; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| storage ref | str | 10 |
| reserve amount | dec | 15 |
| cargo class | code | 4 |
| cancelled flag | bool | 1 |
| vessel name | str | 40 |
| currency code | code | 3 |
| deductible amount | dec | 15 |
| surveyor ref | str | 12 |
| remarks | str | 120 |
| peril code | code | 4 |
| tax amount | dec | 13 |
| effective date | date | 8 |

Owner: Finance team.
