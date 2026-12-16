# Baltic Marine Surveyor

Finance reconciles the baltic marine surveyor totals against the ledger at the end of each period.
The nightly batch picks up open baltic marine surveyor records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| marine ref | str | 16 |
| gross amount | dec | 15 |
| rate pct | dec | 7 |
| remarks | str | 120 |
| updated ts | ts | 26 |
| line count | int | 5 |
| settlement date | date | 8 |
| created by | str | 12 |

Owner: Underwriting team.
