# Amer1Marine Premium

Finance reconciles the amer1marine premium totals against the ledger at the end of each period.
The nightly batch picks up open amer1marine premium records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| marine ref | str | 16 |
| container count | int | 5 |
| reserve amount | dec | 15 |
| currency code | code | 3 |
| status code | code | 3 |
| lien flag | bool | 1 |
| remarks | str | 120 |
| gross amount | dec | 15 |
| cancelled flag | bool | 1 |
| updated ts | ts | 26 |
| cargo class | code | 4 |
| rate pct | dec | 7 |
| insured name | str | 60 |

Owner: Finance team.
