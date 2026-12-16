# Amer Fleet Port

Finance reconciles the amer fleet port totals against the ledger at the end of each period.
Underwriting authority limits apply to the amer fleet port; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| fleet ref | str | 16 |
| vessel name | str | 40 |
| broker ref | str | 14 |
| tax amount | dec | 13 |
| insured name | str | 60 |
| created by | str | 12 |
| created ts | ts | 26 |
| country code | code | 2 |
| container count | int | 5 |

Owner: Finance team.
