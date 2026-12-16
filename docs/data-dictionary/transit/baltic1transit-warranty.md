# Baltic1Transit Warranty

Finance reconciles the baltic1transit warranty totals against the ledger at the end of each period.
Underwriting authority limits apply to the baltic1transit warranty; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| transit ref | str | 16 |
| status code | code | 3 |
| quantity | int | 9 |
| updated ts | ts | 26 |
| deductible amount | dec | 15 |
| peril code | code | 4 |
| rate pct | dec | 7 |
| country code | code | 2 |
| remarks | str | 120 |
| lien flag | bool | 1 |

Owner: Reinsurance team.
