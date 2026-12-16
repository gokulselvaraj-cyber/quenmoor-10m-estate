# Amer1Inland Reconciliation

The nightly batch picks up open amer1inland reconciliation records and carries them into the bordereau extract.
Finance reconciles the amer1inland reconciliation totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| inland ref | str | 16 |
| line count | int | 5 |
| peril code | code | 4 |
| treaty ref | str | 12 |
| updated ts | ts | 26 |
| reserve amount | dec | 15 |
| voyage ref | str | 16 |
| rate pct | dec | 7 |
| country code | code | 2 |

Owner: Claims team.
