# Nordic Reinsurance Settlement

Underwriting authority limits apply to the nordic reinsurance settlement; amounts above the limit go to a referral queue.
Finance reconciles the nordic reinsurance settlement totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| reinsurance ref | str | 16 |
| remarks | str | 120 |
| tax amount | dec | 13 |
| vessel name | str | 40 |
| cancelled flag | bool | 1 |
| reserve amount | dec | 15 |
| sum insured | dec | 15 |
| approved flag | bool | 1 |
| contact email | str | 80 |
| peril code | code | 4 |
| voyage ref | str | 16 |

Owner: Claims team.
