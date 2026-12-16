# Emea2Broker Surveyor

Finance reconciles the emea2broker surveyor totals against the ledger at the end of each period.
The emea2broker surveyor is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| broker ref | str | 12 |
| vessel name | str | 40 |
| cancelled flag | bool | 1 |
| port of discharge | str | 5 |
| effective date | date | 8 |
| expiry date | date | 8 |
| tax amount | dec | 13 |
| surveyor ref | str | 12 |
| quantity | int | 9 |
| gross amount | dec | 15 |
| rate pct | dec | 7 |
| line count | int | 5 |

Owner: Claims team.
