# Apac Offshore Endorsement

Finance reconciles the apac offshore endorsement totals against the ledger at the end of each period.
Underwriting authority limits apply to the apac offshore endorsement; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| offshore ref | str | 10 |
| rate pct | dec | 7 |
| port of loading | str | 5 |
| country code | code | 2 |
| created ts | ts | 26 |
| quantity | int | 9 |
| insured name | str | 60 |
| remarks | str | 120 |
| created by | str | 12 |
| line count | int | 5 |

Owner: Reinsurance team.
