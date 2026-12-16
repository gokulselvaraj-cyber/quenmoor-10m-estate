# Iberia Liability Claim

Every change to a iberia liability claim is written to the audit table with the user id and a timestamp.
Every change to a iberia liability claim is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| liability ref | str | 12 |
| vessel name | str | 40 |
| sum insured | dec | 15 |
| cargo class | code | 4 |
| peril code | code | 4 |
| settlement date | date | 8 |
| gross amount | dec | 15 |
| treaty ref | str | 12 |
| approved flag | bool | 1 |
| remarks | str | 120 |
| line count | int | 5 |
| voyage ref | str | 16 |
| effective date | date | 8 |

Owner: Finance team.
