# Apac Broker Incident

Underwriting authority limits apply to the apac broker incident; amounts above the limit go to a referral queue.
Finance reconciles the apac broker incident totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| broker ref | str | 12 |
| port of discharge | str | 5 |
| updated ts | ts | 26 |
| peril code | code | 4 |
| vessel name | str | 40 |
| cargo class | code | 4 |
| settlement date | date | 8 |
| lien flag | bool | 1 |

Owner: Reinsurance team.
