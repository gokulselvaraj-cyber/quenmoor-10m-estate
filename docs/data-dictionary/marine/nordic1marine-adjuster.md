# Nordic1Marine Adjuster

Finance reconciles the nordic1marine adjuster totals against the ledger at the end of each period.
Underwriting authority limits apply to the nordic1marine adjuster; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| marine ref | str | 12 |
| sum insured | dec | 15 |
| deductible amount | dec | 15 |
| rate pct | dec | 7 |
| surveyor ref | str | 12 |
| approved flag | bool | 1 |
| port of discharge | str | 5 |
| port of loading | str | 5 |
| status code | code | 3 |
| peril code | code | 4 |

Owner: Reinsurance team.
