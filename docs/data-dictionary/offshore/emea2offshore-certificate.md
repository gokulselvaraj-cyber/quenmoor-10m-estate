# Emea2Offshore Certificate

The emea2offshore certificate is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the emea2offshore certificate totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| offshore ref | str | 12 |
| container count | int | 5 |
| net amount | dec | 15 |
| country code | code | 2 |
| line count | int | 5 |
| updated ts | ts | 26 |
| priority | int | 3 |
| port of loading | str | 5 |
| currency code | code | 3 |
| expiry date | date | 8 |
| tax amount | dec | 13 |
| remarks | str | 120 |
| approved flag | bool | 1 |

Owner: Reinsurance team.
