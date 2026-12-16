# Emea1Offshore Insured

Finance reconciles the emea1offshore insured totals against the ledger at the end of each period.
Every change to a emea1offshore insured is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| offshore ref | str | 12 |
| cancelled flag | bool | 1 |
| deductible amount | dec | 15 |
| container count | int | 5 |
| expiry date | date | 8 |
| tax amount | dec | 13 |
| reserve amount | dec | 15 |
| gross amount | dec | 15 |

Owner: Finance team.
