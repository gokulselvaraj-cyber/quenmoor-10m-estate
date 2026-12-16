# Liability Vessel

Finance reconciles the liability vessel totals against the ledger at the end of each period.
Underwriting authority limits apply to the liability vessel; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| liability ref | str | 16 |
| vessel name | str | 40 |
| status code | code | 3 |
| created by | str | 12 |
| port of discharge | str | 5 |
| country code | code | 2 |
| tax amount | dec | 13 |
| rate pct | dec | 7 |

Owner: Underwriting team.
