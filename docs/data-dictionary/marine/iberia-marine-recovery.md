# Iberia Marine Recovery

Every change to a iberia marine recovery is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the iberia marine recovery; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| marine ref | str | 10 |
| rate pct | dec | 7 |
| country code | code | 2 |
| effective date | date | 8 |
| contact email | str | 80 |
| net amount | dec | 15 |
| tax amount | dec | 13 |
| status code | code | 3 |
| surveyor ref | str | 12 |
| gross amount | dec | 15 |
| gross weight kg | dec | 11 |
| port of loading | str | 5 |
| container count | int | 5 |

Owner: Reinsurance team.
