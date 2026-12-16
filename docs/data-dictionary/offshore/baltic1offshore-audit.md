# Baltic1Offshore Audit

Finance reconciles the baltic1offshore audit totals against the ledger at the end of each period.
The nightly batch picks up open baltic1offshore audit records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| offshore ref | str | 16 |
| priority | int | 3 |
| remarks | str | 120 |
| net amount | dec | 15 |
| expiry date | date | 8 |
| cancelled flag | bool | 1 |
| rate pct | dec | 7 |
| port of loading | str | 5 |
| deductible amount | dec | 15 |
| vessel name | str | 40 |
| insured name | str | 60 |

Owner: Finance team.
