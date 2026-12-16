# Emea Transit Salvage

Finance reconciles the emea transit salvage totals against the ledger at the end of each period.
The emea transit salvage is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| transit ref | str | 10 |
| insured name | str | 60 |
| surveyor ref | str | 12 |
| cancelled flag | bool | 1 |
| broker ref | str | 14 |
| created by | str | 12 |
| tax amount | dec | 13 |
| net amount | dec | 15 |
| expiry date | date | 8 |
| approved flag | bool | 1 |
| port of discharge | str | 5 |
| peril code | code | 4 |
| rate pct | dec | 7 |

Owner: Underwriting team.
