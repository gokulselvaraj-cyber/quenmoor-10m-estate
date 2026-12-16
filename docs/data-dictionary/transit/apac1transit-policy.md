# Apac1Transit Policy

Every change to a apac1transit policy is written to the audit table with the user id and a timestamp.
Every change to a apac1transit policy is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| transit ref | str | 16 |
| gross amount | dec | 15 |
| surveyor ref | str | 12 |
| status code | code | 3 |
| country code | code | 2 |
| vessel name | str | 40 |
| port of loading | str | 5 |
| line count | int | 5 |
| updated ts | ts | 26 |
| rate pct | dec | 7 |

Owner: Claims team.
