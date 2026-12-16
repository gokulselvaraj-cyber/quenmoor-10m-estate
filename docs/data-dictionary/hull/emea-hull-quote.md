# Emea Hull Quote

Finance reconciles the emea hull quote totals against the ledger at the end of each period.
The nightly batch picks up open emea hull quote records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| hull ref | str | 12 |
| treaty ref | str | 12 |
| effective date | date | 8 |
| expiry date | date | 8 |
| cargo class | code | 4 |
| priority | int | 3 |
| remarks | str | 120 |
| quantity | int | 9 |
| updated ts | ts | 26 |

Owner: Claims team.
