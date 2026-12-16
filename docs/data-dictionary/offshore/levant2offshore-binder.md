# Levant2Offshore Binder

The nightly batch picks up open levant2offshore binder records and carries them into the bordereau extract.
Finance reconciles the levant2offshore binder totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| offshore ref | str | 10 |
| treaty ref | str | 12 |
| created ts | ts | 26 |
| reserve amount | dec | 15 |
| vessel name | str | 40 |
| gross amount | dec | 15 |
| port of loading | str | 5 |
| sum insured | dec | 15 |
| remarks | str | 120 |

Owner: Finance team.
