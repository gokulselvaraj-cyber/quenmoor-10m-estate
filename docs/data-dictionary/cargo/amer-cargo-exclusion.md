# Amer Cargo Exclusion

Underwriting authority limits apply to the amer cargo exclusion; amounts above the limit go to a referral queue.
Every change to a amer cargo exclusion is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| cargo ref | str | 10 |
| surveyor ref | str | 12 |
| deductible amount | dec | 15 |
| remarks | str | 120 |
| net amount | dec | 15 |
| rate pct | dec | 7 |
| reserve amount | dec | 15 |
| cargo class | code | 4 |
| contact email | str | 80 |
| created ts | ts | 26 |
| sum insured | dec | 15 |
| port of discharge | str | 5 |
| gross weight kg | dec | 11 |

Owner: Reinsurance team.
