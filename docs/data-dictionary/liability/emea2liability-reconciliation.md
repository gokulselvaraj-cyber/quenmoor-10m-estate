# Emea2Liability Reconciliation

Every change to a emea2liability reconciliation is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the emea2liability reconciliation; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| liability ref | str | 12 |
| broker ref | str | 14 |
| priority | int | 3 |
| lien flag | bool | 1 |
| gross amount | dec | 15 |
| remarks | str | 120 |
| quantity | int | 9 |
| gross weight kg | dec | 11 |
| reserve amount | dec | 15 |

Owner: Finance team.
