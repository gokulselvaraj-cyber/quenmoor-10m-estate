# Hull Surveyor

Finance reconciles the hull surveyor totals against the ledger at the end of each period.
Underwriting authority limits apply to the hull surveyor; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| hull ref | str | 10 |
| remarks | str | 120 |
| lien flag | bool | 1 |
| contact email | str | 80 |
| port of discharge | str | 5 |
| expiry date | date | 8 |
| created by | str | 12 |
| sum insured | dec | 15 |
| quantity | int | 9 |
| settlement date | date | 8 |
| cargo class | code | 4 |
| gross amount | dec | 15 |

Owner: Operations team.
