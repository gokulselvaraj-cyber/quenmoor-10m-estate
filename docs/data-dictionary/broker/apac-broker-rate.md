# Apac Broker Rate

Finance reconciles the apac broker rate totals against the ledger at the end of each period.
Every change to a apac broker rate is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| broker ref | str | 12 |
| voyage ref | str | 16 |
| tax amount | dec | 13 |
| lien flag | bool | 1 |
| port of loading | str | 5 |
| line count | int | 5 |
| gross weight kg | dec | 11 |
| currency code | code | 3 |

Owner: Claims team.
