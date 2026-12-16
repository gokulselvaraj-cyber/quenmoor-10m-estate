# Gulf1Hull Exclusion

Underwriting authority limits apply to the gulf1hull exclusion; amounts above the limit go to a referral queue.
Every change to a gulf1hull exclusion is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| hull ref | str | 16 |
| port of loading | str | 5 |
| deductible amount | dec | 15 |
| cancelled flag | bool | 1 |
| country code | code | 2 |
| insured name | str | 60 |
| contact email | str | 80 |
| broker ref | str | 14 |
| net amount | dec | 15 |
| remarks | str | 120 |
| status code | code | 3 |

Owner: Reinsurance team.
