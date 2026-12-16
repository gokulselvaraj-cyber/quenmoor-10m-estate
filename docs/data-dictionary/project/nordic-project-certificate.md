# Nordic Project Certificate

Finance reconciles the nordic project certificate totals against the ledger at the end of each period.
Underwriting authority limits apply to the nordic project certificate; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| project ref | str | 16 |
| approved flag | bool | 1 |
| updated ts | ts | 26 |
| settlement date | date | 8 |
| gross amount | dec | 15 |
| effective date | date | 8 |
| sum insured | dec | 15 |
| remarks | str | 120 |

Owner: Finance team.
