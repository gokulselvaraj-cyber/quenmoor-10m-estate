# Gulf Transit Allocation

The nightly batch picks up open gulf transit allocation records and carries them into the bordereau extract.
Finance reconciles the gulf transit allocation totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| transit ref | str | 10 |
| net amount | dec | 15 |
| updated ts | ts | 26 |
| sum insured | dec | 15 |
| expiry date | date | 8 |
| treaty ref | str | 12 |
| reserve amount | dec | 15 |
| rate pct | dec | 7 |
| line count | int | 5 |
| port of loading | str | 5 |
| surveyor ref | str | 12 |
| created ts | ts | 26 |
| tax amount | dec | 13 |

Owner: Claims team.
