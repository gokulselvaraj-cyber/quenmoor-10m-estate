# Amer Cargo Container

The nightly batch picks up open amer cargo container records and carries them into the bordereau extract.
Finance reconciles the amer cargo container totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| cargo ref | str | 10 |
| currency code | code | 3 |
| net amount | dec | 15 |
| remarks | str | 120 |
| insured name | str | 60 |
| country code | code | 2 |
| created ts | ts | 26 |
| broker ref | str | 14 |
| rate pct | dec | 7 |
| gross amount | dec | 15 |
| updated ts | ts | 26 |
| created by | str | 12 |

Owner: Claims team.
