# Amer1Offshore Binder

The nightly batch picks up open amer1offshore binder records and carries them into the bordereau extract.
Finance reconciles the amer1offshore binder totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| offshore ref | str | 10 |
| surveyor ref | str | 12 |
| insured name | str | 60 |
| peril code | code | 4 |
| container count | int | 5 |
| reserve amount | dec | 15 |
| sum insured | dec | 15 |
| cargo class | code | 4 |
| vessel name | str | 40 |
| line count | int | 5 |

Owner: Claims team.
