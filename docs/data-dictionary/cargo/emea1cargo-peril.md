# Emea1Cargo Peril

The nightly batch picks up open emea1cargo peril records and carries them into the bordereau extract.
Finance reconciles the emea1cargo peril totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| cargo ref | str | 12 |
| port of discharge | str | 5 |
| contact email | str | 80 |
| quantity | int | 9 |
| rate pct | dec | 7 |
| reserve amount | dec | 15 |
| treaty ref | str | 12 |
| created ts | ts | 26 |
| cargo class | code | 4 |
| sum insured | dec | 15 |
| tax amount | dec | 13 |

Owner: Finance team.
