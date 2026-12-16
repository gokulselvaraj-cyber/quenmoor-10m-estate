# Emea1Hull Binder

Finance reconciles the emea1hull binder totals against the ledger at the end of each period.
The nightly batch picks up open emea1hull binder records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| hull ref | str | 16 |
| currency code | code | 3 |
| insured name | str | 60 |
| broker ref | str | 14 |
| updated ts | ts | 26 |
| net amount | dec | 15 |
| cancelled flag | bool | 1 |
| treaty ref | str | 12 |
| quantity | int | 9 |
| country code | code | 2 |

Owner: Underwriting team.
