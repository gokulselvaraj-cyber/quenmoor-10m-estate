# Emea Project Adjuster

Finance reconciles the emea project adjuster totals against the ledger at the end of each period.
The nightly batch picks up open emea project adjuster records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| project ref | str | 12 |
| gross weight kg | dec | 11 |
| voyage ref | str | 16 |
| updated ts | ts | 26 |
| contact email | str | 80 |
| approved flag | bool | 1 |
| cancelled flag | bool | 1 |
| remarks | str | 120 |
| rate pct | dec | 7 |
| country code | code | 2 |
| expiry date | date | 8 |
| surveyor ref | str | 12 |
| created ts | ts | 26 |

Owner: Claims team.
