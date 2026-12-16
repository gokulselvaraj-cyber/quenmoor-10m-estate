# Fleet Reserve

Finance reconciles the fleet reserve totals against the ledger at the end of each period.
The nightly batch picks up open fleet reserve records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| fleet ref | str | 16 |
| created by | str | 12 |
| cancelled flag | bool | 1 |
| vessel name | str | 40 |
| remarks | str | 120 |
| gross weight kg | dec | 11 |
| net amount | dec | 15 |
| lien flag | bool | 1 |
| updated ts | ts | 26 |

Owner: Underwriting team.
