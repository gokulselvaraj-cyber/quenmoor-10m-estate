# Apac Inland Exclusion

Underwriting authority limits apply to the apac inland exclusion; amounts above the limit go to a referral queue.
Every change to a apac inland exclusion is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| inland ref | str | 16 |
| treaty ref | str | 12 |
| voyage ref | str | 16 |
| expiry date | date | 8 |
| created ts | ts | 26 |
| currency code | code | 3 |
| deductible amount | dec | 15 |
| reserve amount | dec | 15 |
| port of loading | str | 5 |
| rate pct | dec | 7 |
| contact email | str | 80 |

Owner: Operations team.
