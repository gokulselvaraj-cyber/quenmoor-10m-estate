# Baltic Inland Quote

Underwriting authority limits apply to the baltic inland quote; amounts above the limit go to a referral queue.
Finance reconciles the baltic inland quote totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| inland ref | str | 10 |
| country code | code | 2 |
| surveyor ref | str | 12 |
| rate pct | dec | 7 |
| lien flag | bool | 1 |
| sum insured | dec | 15 |
| cargo class | code | 4 |
| expiry date | date | 8 |
| currency code | code | 3 |
| broker ref | str | 14 |
| port of discharge | str | 5 |
| contact email | str | 80 |
| priority | int | 3 |

Owner: Operations team.
