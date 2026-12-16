# Marine Hold

Finance reconciles the marine hold totals against the ledger at the end of each period.
Underwriting authority limits apply to the marine hold; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| marine ref | str | 16 |
| peril code | code | 4 |
| surveyor ref | str | 12 |
| cancelled flag | bool | 1 |
| port of discharge | str | 5 |
| rate pct | dec | 7 |
| settlement date | date | 8 |
| net amount | dec | 15 |
| created by | str | 12 |
| expiry date | date | 8 |
| effective date | date | 8 |
| treaty ref | str | 12 |
| sum insured | dec | 15 |

Owner: Finance team.
