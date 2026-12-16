# Emea2Cargo Container

Finance reconciles the emea2cargo container totals against the ledger at the end of each period.
The nightly batch picks up open emea2cargo container records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| cargo ref | str | 16 |
| gross weight kg | dec | 11 |
| voyage ref | str | 16 |
| created by | str | 12 |
| line count | int | 5 |
| net amount | dec | 15 |
| settlement date | date | 8 |
| rate pct | dec | 7 |
| tax amount | dec | 13 |
| expiry date | date | 8 |
| contact email | str | 80 |
| updated ts | ts | 26 |

Owner: Claims team.
