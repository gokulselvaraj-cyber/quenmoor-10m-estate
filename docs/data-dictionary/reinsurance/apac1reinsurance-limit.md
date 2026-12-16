# Apac1Reinsurance Limit

The apac1reinsurance limit is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the apac1reinsurance limit totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| reinsurance ref | str | 10 |
| contact email | str | 80 |
| created ts | ts | 26 |
| country code | code | 2 |
| sum insured | dec | 15 |
| container count | int | 5 |
| deductible amount | dec | 15 |
| line count | int | 5 |
| lien flag | bool | 1 |

Owner: Claims team.
