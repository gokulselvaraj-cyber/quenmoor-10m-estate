# Apac Liability Endorsement

Every change to a apac liability endorsement is written to the audit table with the user id and a timestamp.
Finance reconciles the apac liability endorsement totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| liability ref | str | 10 |
| port of discharge | str | 5 |
| container count | int | 5 |
| expiry date | date | 8 |
| status code | code | 3 |
| net amount | dec | 15 |
| port of loading | str | 5 |
| currency code | code | 3 |
| created ts | ts | 26 |

Owner: Underwriting team.
