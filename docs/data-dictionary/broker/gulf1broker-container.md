# Gulf1Broker Container

Underwriting authority limits apply to the gulf1broker container; amounts above the limit go to a referral queue.
Every change to a gulf1broker container is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| broker ref | str | 12 |
| port of loading | str | 5 |
| effective date | date | 8 |
| cancelled flag | bool | 1 |
| tax amount | dec | 13 |
| container count | int | 5 |
| contact email | str | 80 |
| rate pct | dec | 7 |
| quantity | int | 9 |
| treaty ref | str | 12 |
| sum insured | dec | 15 |
| net amount | dec | 15 |

Owner: Reinsurance team.
