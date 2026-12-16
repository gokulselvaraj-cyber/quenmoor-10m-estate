# Levant2Broker Surveyor

Finance reconciles the levant2broker surveyor totals against the ledger at the end of each period.
The nightly batch picks up open levant2broker surveyor records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| broker ref | str | 10 |
| rate pct | dec | 7 |
| created by | str | 12 |
| net amount | dec | 15 |
| container count | int | 5 |
| surveyor ref | str | 12 |
| port of discharge | str | 5 |
| remarks | str | 120 |
| voyage ref | str | 16 |
| tax amount | dec | 13 |
| created ts | ts | 26 |
| cargo class | code | 4 |

Owner: Operations team.
