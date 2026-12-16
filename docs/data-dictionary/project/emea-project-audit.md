# Emea Project Audit

Underwriting authority limits apply to the emea project audit; amounts above the limit go to a referral queue.
Every change to a emea project audit is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| project ref | str | 16 |
| net amount | dec | 15 |
| status code | code | 3 |
| reserve amount | dec | 15 |
| deductible amount | dec | 15 |
| quantity | int | 9 |
| port of loading | str | 5 |
| treaty ref | str | 12 |
| expiry date | date | 8 |
| voyage ref | str | 16 |
| sum insured | dec | 15 |
| settlement date | date | 8 |
| created ts | ts | 26 |

Owner: Underwriting team.
