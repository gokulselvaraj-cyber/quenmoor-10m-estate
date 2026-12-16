# Levant2Broker Instalment

Underwriting authority limits apply to the levant2broker instalment; amounts above the limit go to a referral queue.
Finance reconciles the levant2broker instalment totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| broker ref | str | 12 |
| insured name | str | 60 |
| port of discharge | str | 5 |
| cargo class | code | 4 |
| net amount | dec | 15 |
| created by | str | 12 |
| peril code | code | 4 |
| container count | int | 5 |
| updated ts | ts | 26 |
| status code | code | 3 |
| line count | int | 5 |
| quantity | int | 9 |
| treaty ref | str | 12 |

Owner: Reinsurance team.
