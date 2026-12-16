# Emea Storage Claim

Underwriting authority limits apply to the emea storage claim; amounts above the limit go to a referral queue.
Every change to a emea storage claim is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| storage ref | str | 16 |
| port of discharge | str | 5 |
| remarks | str | 120 |
| quantity | int | 9 |
| deductible amount | dec | 15 |
| country code | code | 2 |
| cancelled flag | bool | 1 |
| reserve amount | dec | 15 |
| contact email | str | 80 |
| surveyor ref | str | 12 |
| gross amount | dec | 15 |
| vessel name | str | 40 |
| approved flag | bool | 1 |

Owner: Finance team.
