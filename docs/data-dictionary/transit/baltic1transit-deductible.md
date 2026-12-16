# Baltic1Transit Deductible

Finance reconciles the baltic1transit deductible totals against the ledger at the end of each period.
Underwriting authority limits apply to the baltic1transit deductible; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| transit ref | str | 16 |
| peril code | code | 4 |
| tax amount | dec | 13 |
| rate pct | dec | 7 |
| effective date | date | 8 |
| net amount | dec | 15 |
| updated ts | ts | 26 |
| approved flag | bool | 1 |

Owner: Operations team.
