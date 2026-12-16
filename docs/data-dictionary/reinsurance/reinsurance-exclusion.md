# Reinsurance Exclusion

Every change to a reinsurance exclusion is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the reinsurance exclusion; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| reinsurance ref | str | 12 |
| remarks | str | 120 |
| lien flag | bool | 1 |
| treaty ref | str | 12 |
| contact email | str | 80 |
| net amount | dec | 15 |
| insured name | str | 60 |
| gross weight kg | dec | 11 |
| approved flag | bool | 1 |
| broker ref | str | 14 |
| rate pct | dec | 7 |
| reserve amount | dec | 15 |

Owner: Underwriting team.
