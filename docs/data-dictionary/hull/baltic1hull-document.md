# Baltic1Hull Document

Finance reconciles the baltic1hull document totals against the ledger at the end of each period.
The nightly batch picks up open baltic1hull document records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| hull ref | str | 16 |
| container count | int | 5 |
| created ts | ts | 26 |
| reserve amount | dec | 15 |
| net amount | dec | 15 |
| gross weight kg | dec | 11 |
| expiry date | date | 8 |
| country code | code | 2 |
| broker ref | str | 14 |
| remarks | str | 120 |
| lien flag | bool | 1 |
| cancelled flag | bool | 1 |

Owner: Operations team.
