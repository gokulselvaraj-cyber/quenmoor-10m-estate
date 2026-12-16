# Nordic Broker Premium

Underwriting authority limits apply to the nordic broker premium; amounts above the limit go to a referral queue.
Every change to a nordic broker premium is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| broker ref | str | 16 |
| insured name | str | 60 |
| gross amount | dec | 15 |
| created by | str | 12 |
| port of loading | str | 5 |
| quantity | int | 9 |
| deductible amount | dec | 15 |
| rate pct | dec | 7 |
| contact email | str | 80 |
| reserve amount | dec | 15 |
| expiry date | date | 8 |
| container count | int | 5 |
| settlement date | date | 8 |

Owner: Operations team.
