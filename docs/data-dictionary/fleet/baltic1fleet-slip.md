# Baltic1Fleet Slip

Finance reconciles the baltic1fleet slip totals against the ledger at the end of each period.
Underwriting authority limits apply to the baltic1fleet slip; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| fleet ref | str | 10 |
| priority | int | 3 |
| insured name | str | 60 |
| rate pct | dec | 7 |
| expiry date | date | 8 |
| sum insured | dec | 15 |
| surveyor ref | str | 12 |
| net amount | dec | 15 |

Owner: Claims team.
