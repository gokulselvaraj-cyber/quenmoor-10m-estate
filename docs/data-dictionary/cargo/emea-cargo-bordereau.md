# Emea Cargo Bordereau

The nightly batch picks up open emea cargo bordereau records and carries them into the bordereau extract.
Finance reconciles the emea cargo bordereau totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| cargo ref | str | 10 |
| net amount | dec | 15 |
| voyage ref | str | 16 |
| port of loading | str | 5 |
| status code | code | 3 |
| rate pct | dec | 7 |
| gross weight kg | dec | 11 |
| treaty ref | str | 12 |
| port of discharge | str | 5 |
| insured name | str | 60 |
| contact email | str | 80 |

Owner: Finance team.
