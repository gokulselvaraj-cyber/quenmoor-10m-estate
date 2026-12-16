# Iberia1Storage Exclusion

Every change to a iberia1storage exclusion is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the iberia1storage exclusion; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| storage ref | str | 16 |
| rate pct | dec | 7 |
| cancelled flag | bool | 1 |
| port of loading | str | 5 |
| quantity | int | 9 |
| insured name | str | 60 |
| status code | code | 3 |
| approved flag | bool | 1 |
| gross amount | dec | 15 |
| contact email | str | 80 |

Owner: Operations team.
