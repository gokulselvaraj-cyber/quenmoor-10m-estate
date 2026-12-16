# Gulf1Hull Journal

Underwriting authority limits apply to the gulf1hull journal; amounts above the limit go to a referral queue.
Finance reconciles the gulf1hull journal totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| hull ref | str | 10 |
| sum insured | dec | 15 |
| remarks | str | 120 |
| surveyor ref | str | 12 |
| lien flag | bool | 1 |
| deductible amount | dec | 15 |
| quantity | int | 9 |
| cargo class | code | 4 |
| currency code | code | 3 |
| rate pct | dec | 7 |
| net amount | dec | 15 |

Owner: Operations team.
