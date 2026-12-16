# Nordic Transit Journal

Finance reconciles the nordic transit journal totals against the ledger at the end of each period.
The nightly batch picks up open nordic transit journal records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| transit ref | str | 10 |
| cargo class | code | 4 |
| gross amount | dec | 15 |
| approved flag | bool | 1 |
| surveyor ref | str | 12 |
| rate pct | dec | 7 |
| reserve amount | dec | 15 |
| lien flag | bool | 1 |
| peril code | code | 4 |
| expiry date | date | 8 |
| created by | str | 12 |
| tax amount | dec | 13 |
| updated ts | ts | 26 |

Owner: Claims team.
