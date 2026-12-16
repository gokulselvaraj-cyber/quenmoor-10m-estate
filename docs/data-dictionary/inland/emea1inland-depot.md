# Emea1Inland Depot

Finance reconciles the emea1inland depot totals against the ledger at the end of each period.
Underwriting authority limits apply to the emea1inland depot; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| inland ref | str | 12 |
| surveyor ref | str | 12 |
| created ts | ts | 26 |
| insured name | str | 60 |
| expiry date | date | 8 |
| gross amount | dec | 15 |
| port of discharge | str | 5 |
| sum insured | dec | 15 |
| quantity | int | 9 |
| currency code | code | 3 |
| net amount | dec | 15 |

Owner: Claims team.
