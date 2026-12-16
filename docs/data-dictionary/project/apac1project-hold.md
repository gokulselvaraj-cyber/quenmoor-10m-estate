# Apac1Project Hold

Every change to a apac1project hold is written to the audit table with the user id and a timestamp.
Every change to a apac1project hold is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| project ref | str | 12 |
| cancelled flag | bool | 1 |
| status code | code | 3 |
| port of loading | str | 5 |
| net amount | dec | 15 |
| contact email | str | 80 |
| port of discharge | str | 5 |
| currency code | code | 3 |
| surveyor ref | str | 12 |

Owner: Reinsurance team.
