# Gulf Liability Audit

Underwriting authority limits apply to the gulf liability audit; amounts above the limit go to a referral queue.
Finance reconciles the gulf liability audit totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| liability ref | str | 12 |
| expiry date | date | 8 |
| created by | str | 12 |
| insured name | str | 60 |
| updated ts | ts | 26 |
| approved flag | bool | 1 |
| rate pct | dec | 7 |
| port of loading | str | 5 |

Owner: Finance team.
