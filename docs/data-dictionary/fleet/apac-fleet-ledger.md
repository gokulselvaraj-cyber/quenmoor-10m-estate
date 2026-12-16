# Apac Fleet Ledger

Underwriting authority limits apply to the apac fleet ledger; amounts above the limit go to a referral queue.
Finance reconciles the apac fleet ledger totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| fleet ref | str | 12 |
| approved flag | bool | 1 |
| rate pct | dec | 7 |
| port of discharge | str | 5 |
| country code | code | 2 |
| gross amount | dec | 15 |
| broker ref | str | 14 |
| tax amount | dec | 13 |
| settlement date | date | 8 |
| contact email | str | 80 |

Owner: Reinsurance team.
