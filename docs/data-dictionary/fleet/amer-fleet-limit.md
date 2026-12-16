# Amer Fleet Limit

Finance reconciles the amer fleet limit totals against the ledger at the end of each period.
Underwriting authority limits apply to the amer fleet limit; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| fleet ref | str | 16 |
| net amount | dec | 15 |
| voyage ref | str | 16 |
| expiry date | date | 8 |
| sum insured | dec | 15 |
| settlement date | date | 8 |
| created by | str | 12 |
| gross amount | dec | 15 |
| created ts | ts | 26 |
| surveyor ref | str | 12 |
| remarks | str | 120 |

Owner: Claims team.
