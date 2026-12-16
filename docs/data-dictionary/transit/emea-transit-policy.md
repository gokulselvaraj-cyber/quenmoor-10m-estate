# Emea Transit Policy

Every change to a emea transit policy is written to the audit table with the user id and a timestamp.
Finance reconciles the emea transit policy totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| transit ref | str | 12 |
| broker ref | str | 14 |
| cargo class | code | 4 |
| line count | int | 5 |
| gross amount | dec | 15 |
| vessel name | str | 40 |
| effective date | date | 8 |
| voyage ref | str | 16 |
| remarks | str | 120 |
| status code | code | 3 |
| net amount | dec | 15 |

Owner: Operations team.
