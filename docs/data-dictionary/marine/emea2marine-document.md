# Emea2Marine Document

The nightly batch picks up open emea2marine document records and carries them into the bordereau extract.
Finance reconciles the emea2marine document totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| marine ref | str | 16 |
| surveyor ref | str | 12 |
| rate pct | dec | 7 |
| container count | int | 5 |
| priority | int | 3 |
| gross amount | dec | 15 |
| broker ref | str | 14 |
| cancelled flag | bool | 1 |
| voyage ref | str | 16 |
| cargo class | code | 4 |

Owner: Operations team.
