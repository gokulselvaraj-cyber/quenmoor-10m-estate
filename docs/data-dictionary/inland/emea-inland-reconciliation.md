# Emea Inland Reconciliation

Every change to a emea inland reconciliation is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the emea inland reconciliation; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| inland ref | str | 12 |
| country code | code | 2 |
| port of discharge | str | 5 |
| surveyor ref | str | 12 |
| created by | str | 12 |
| lien flag | bool | 1 |
| remarks | str | 120 |
| broker ref | str | 14 |
| port of loading | str | 5 |
| insured name | str | 60 |
| currency code | code | 3 |
| gross weight kg | dec | 11 |
| rate pct | dec | 7 |

Owner: Underwriting team.
