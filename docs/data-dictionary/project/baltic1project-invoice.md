# Baltic1Project Invoice

Finance reconciles the baltic1project invoice totals against the ledger at the end of each period.
The nightly batch picks up open baltic1project invoice records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| project ref | str | 12 |
| net amount | dec | 15 |
| treaty ref | str | 12 |
| expiry date | date | 8 |
| reserve amount | dec | 15 |
| lien flag | bool | 1 |
| peril code | code | 4 |
| tax amount | dec | 13 |
| broker ref | str | 14 |

Owner: Reinsurance team.
