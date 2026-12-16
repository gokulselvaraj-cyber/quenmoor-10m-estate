# Iberia Marine Slip

Underwriting authority limits apply to the iberia marine slip; amounts above the limit go to a referral queue.
Finance reconciles the iberia marine slip totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| marine ref | str | 10 |
| peril code | code | 4 |
| created by | str | 12 |
| line count | int | 5 |
| gross amount | dec | 15 |
| lien flag | bool | 1 |
| port of loading | str | 5 |
| surveyor ref | str | 12 |
| rate pct | dec | 7 |
| container count | int | 5 |
| currency code | code | 3 |
| insured name | str | 60 |
| approved flag | bool | 1 |

Owner: Operations team.
