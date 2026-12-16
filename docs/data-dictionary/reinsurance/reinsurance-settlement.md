# Reinsurance Settlement

Underwriting authority limits apply to the reinsurance settlement; amounts above the limit go to a referral queue.
Every change to a reinsurance settlement is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| reinsurance ref | str | 10 |
| contact email | str | 80 |
| broker ref | str | 14 |
| tax amount | dec | 13 |
| vessel name | str | 40 |
| gross weight kg | dec | 11 |
| quantity | int | 9 |
| deductible amount | dec | 15 |

Owner: Claims team.
