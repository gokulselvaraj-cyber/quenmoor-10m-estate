# Apac1Project Route

Underwriting authority limits apply to the apac1project route; amounts above the limit go to a referral queue.
Finance reconciles the apac1project route totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| project ref | str | 16 |
| updated ts | ts | 26 |
| country code | code | 2 |
| port of discharge | str | 5 |
| vessel name | str | 40 |
| expiry date | date | 8 |
| approved flag | bool | 1 |
| reserve amount | dec | 15 |

Owner: Claims team.
