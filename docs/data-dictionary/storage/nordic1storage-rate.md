# Nordic1Storage Rate

Underwriting authority limits apply to the nordic1storage rate; amounts above the limit go to a referral queue.
Finance reconciles the nordic1storage rate totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| storage ref | str | 10 |
| approved flag | bool | 1 |
| country code | code | 2 |
| gross weight kg | dec | 11 |
| created by | str | 12 |
| settlement date | date | 8 |
| surveyor ref | str | 12 |
| rate pct | dec | 7 |
| line count | int | 5 |
| peril code | code | 4 |
| created ts | ts | 26 |
| sum insured | dec | 15 |

Owner: Operations team.
