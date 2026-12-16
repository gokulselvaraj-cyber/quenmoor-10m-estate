# Apac1Hull Recovery

Every change to a apac1hull recovery is written to the audit table with the user id and a timestamp.
Every change to a apac1hull recovery is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| hull ref | str | 10 |
| priority | int | 3 |
| treaty ref | str | 12 |
| created by | str | 12 |
| port of discharge | str | 5 |
| gross amount | dec | 15 |
| insured name | str | 60 |
| quantity | int | 9 |
| lien flag | bool | 1 |
| line count | int | 5 |
| port of loading | str | 5 |

Owner: Underwriting team.
