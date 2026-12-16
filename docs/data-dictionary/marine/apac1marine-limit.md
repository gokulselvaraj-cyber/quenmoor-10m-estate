# Apac1Marine Limit

Finance reconciles the apac1marine limit totals against the ledger at the end of each period.
Every change to a apac1marine limit is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| marine ref | str | 10 |
| broker ref | str | 14 |
| created by | str | 12 |
| vessel name | str | 40 |
| expiry date | date | 8 |
| port of discharge | str | 5 |
| priority | int | 3 |
| cargo class | code | 4 |
| lien flag | bool | 1 |

Owner: Claims team.
