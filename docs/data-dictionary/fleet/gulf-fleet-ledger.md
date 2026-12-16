# Gulf Fleet Ledger

Underwriting authority limits apply to the gulf fleet ledger; amounts above the limit go to a referral queue.
Finance reconciles the gulf fleet ledger totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| fleet ref | str | 16 |
| effective date | date | 8 |
| treaty ref | str | 12 |
| peril code | code | 4 |
| created ts | ts | 26 |
| surveyor ref | str | 12 |
| gross amount | dec | 15 |
| broker ref | str | 14 |
| remarks | str | 120 |
| country code | code | 2 |
| line count | int | 5 |

Owner: Reinsurance team.
