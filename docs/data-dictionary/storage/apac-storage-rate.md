# Apac Storage Rate

Every change to a apac storage rate is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the apac storage rate; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| storage ref | str | 16 |
| broker ref | str | 14 |
| deductible amount | dec | 15 |
| cancelled flag | bool | 1 |
| reserve amount | dec | 15 |
| insured name | str | 60 |
| net amount | dec | 15 |
| surveyor ref | str | 12 |
| treaty ref | str | 12 |
| quantity | int | 9 |

Owner: Claims team.
