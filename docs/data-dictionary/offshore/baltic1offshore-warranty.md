# Baltic1Offshore Warranty

Finance reconciles the baltic1offshore warranty totals against the ledger at the end of each period.
Underwriting authority limits apply to the baltic1offshore warranty; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| offshore ref | str | 16 |
| country code | code | 2 |
| status code | code | 3 |
| lien flag | bool | 1 |
| line count | int | 5 |
| voyage ref | str | 16 |
| approved flag | bool | 1 |
| surveyor ref | str | 12 |
| updated ts | ts | 26 |

Owner: Underwriting team.
