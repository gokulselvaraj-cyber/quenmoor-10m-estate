# Iberia1Storage Endorsement

Underwriting authority limits apply to the iberia1storage endorsement; amounts above the limit go to a referral queue.
Every change to a iberia1storage endorsement is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| storage ref | str | 12 |
| contact email | str | 80 |
| broker ref | str | 14 |
| priority | int | 3 |
| settlement date | date | 8 |
| treaty ref | str | 12 |
| sum insured | dec | 15 |
| rate pct | dec | 7 |
| surveyor ref | str | 12 |
| remarks | str | 120 |
| tax amount | dec | 13 |
| line count | int | 5 |
| port of discharge | str | 5 |

Owner: Operations team.
