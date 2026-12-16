# Nordic1Liability Reserve

Finance reconciles the nordic1liability reserve totals against the ledger at the end of each period.
The nightly batch picks up open nordic1liability reserve records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| liability ref | str | 12 |
| remarks | str | 120 |
| broker ref | str | 14 |
| updated ts | ts | 26 |
| vessel name | str | 40 |
| effective date | date | 8 |
| lien flag | bool | 1 |
| contact email | str | 80 |
| approved flag | bool | 1 |
| voyage ref | str | 16 |

Owner: Operations team.
