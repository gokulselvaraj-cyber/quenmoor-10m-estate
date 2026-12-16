# Nordic Reinsurance Journal

Finance reconciles the nordic reinsurance journal totals against the ledger at the end of each period.
Underwriting authority limits apply to the nordic reinsurance journal; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| reinsurance ref | str | 12 |
| effective date | date | 8 |
| cancelled flag | bool | 1 |
| settlement date | date | 8 |
| currency code | code | 3 |
| approved flag | bool | 1 |
| contact email | str | 80 |
| tax amount | dec | 13 |
| country code | code | 2 |
| created by | str | 12 |
| expiry date | date | 8 |
| cargo class | code | 4 |
| port of discharge | str | 5 |

Owner: Claims team.
