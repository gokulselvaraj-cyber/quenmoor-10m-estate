# Emea2Cargo Binder

Finance reconciles the emea2cargo binder totals against the ledger at the end of each period.
The nightly batch picks up open emea2cargo binder records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| cargo ref | str | 12 |
| remarks | str | 120 |
| contact email | str | 80 |
| treaty ref | str | 12 |
| priority | int | 3 |
| quantity | int | 9 |
| voyage ref | str | 16 |
| created ts | ts | 26 |
| tax amount | dec | 13 |
| rate pct | dec | 7 |
| port of loading | str | 5 |
| created by | str | 12 |

Owner: Operations team.
