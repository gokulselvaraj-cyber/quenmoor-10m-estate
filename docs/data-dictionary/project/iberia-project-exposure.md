# Iberia Project Exposure

The nightly batch picks up open iberia project exposure records and carries them into the bordereau extract.
Finance reconciles the iberia project exposure totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| project ref | str | 12 |
| tax amount | dec | 13 |
| created ts | ts | 26 |
| country code | code | 2 |
| remarks | str | 120 |
| sum insured | dec | 15 |
| insured name | str | 60 |
| rate pct | dec | 7 |
| treaty ref | str | 12 |
| cargo class | code | 4 |
| lien flag | bool | 1 |
| gross amount | dec | 15 |

Owner: Reinsurance team.
