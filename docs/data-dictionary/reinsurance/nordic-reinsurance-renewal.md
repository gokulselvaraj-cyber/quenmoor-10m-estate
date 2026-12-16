# Nordic Reinsurance Renewal

Underwriting authority limits apply to the nordic reinsurance renewal; amounts above the limit go to a referral queue.
Every change to a nordic reinsurance renewal is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| reinsurance ref | str | 12 |
| broker ref | str | 14 |
| insured name | str | 60 |
| contact email | str | 80 |
| rate pct | dec | 7 |
| settlement date | date | 8 |
| quantity | int | 9 |
| effective date | date | 8 |
| updated ts | ts | 26 |
| treaty ref | str | 12 |
| voyage ref | str | 16 |
| gross amount | dec | 15 |

Owner: Reinsurance team.
