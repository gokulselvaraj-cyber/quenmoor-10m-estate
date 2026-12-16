# Emea1Cargo Cancellation

The nightly batch picks up open emea1cargo cancellation records and carries them into the bordereau extract.
Finance reconciles the emea1cargo cancellation totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| cargo ref | str | 16 |
| lien flag | bool | 1 |
| cancelled flag | bool | 1 |
| created ts | ts | 26 |
| treaty ref | str | 12 |
| gross amount | dec | 15 |
| currency code | code | 3 |
| approved flag | bool | 1 |
| line count | int | 5 |

Owner: Claims team.
