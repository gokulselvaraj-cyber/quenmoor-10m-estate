# Apac1Offshore Settlement

Underwriting authority limits apply to the apac1offshore settlement; amounts above the limit go to a referral queue.
Finance reconciles the apac1offshore settlement totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| offshore ref | str | 12 |
| cancelled flag | bool | 1 |
| vessel name | str | 40 |
| gross amount | dec | 15 |
| treaty ref | str | 12 |
| port of loading | str | 5 |
| net amount | dec | 15 |
| peril code | code | 4 |
| effective date | date | 8 |
| settlement date | date | 8 |
| currency code | code | 3 |

Owner: Operations team.
