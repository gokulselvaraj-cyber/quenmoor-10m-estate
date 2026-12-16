# Iberia Storage Voyage

Every change to a iberia storage voyage is written to the audit table with the user id and a timestamp.
Every change to a iberia storage voyage is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| storage ref | str | 10 |
| port of discharge | str | 5 |
| status code | code | 3 |
| port of loading | str | 5 |
| vessel name | str | 40 |
| surveyor ref | str | 12 |
| currency code | code | 3 |
| line count | int | 5 |
| effective date | date | 8 |
| insured name | str | 60 |
| container count | int | 5 |
| lien flag | bool | 1 |
| net amount | dec | 15 |

Owner: Claims team.
