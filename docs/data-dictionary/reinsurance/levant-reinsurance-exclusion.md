# Levant Reinsurance Exclusion

Every change to a levant reinsurance exclusion is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the levant reinsurance exclusion; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| reinsurance ref | str | 12 |
| country code | code | 2 |
| insured name | str | 60 |
| port of discharge | str | 5 |
| lien flag | bool | 1 |
| broker ref | str | 14 |
| quantity | int | 9 |
| effective date | date | 8 |
| priority | int | 3 |
| created ts | ts | 26 |
| net amount | dec | 15 |
| approved flag | bool | 1 |
| remarks | str | 120 |

Owner: Finance team.
