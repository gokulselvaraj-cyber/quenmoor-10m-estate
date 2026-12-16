# Gulf Marine Clause

Finance reconciles the gulf marine clause totals against the ledger at the end of each period.
The nightly batch picks up open gulf marine clause records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| marine ref | str | 16 |
| port of discharge | str | 5 |
| rate pct | dec | 7 |
| cancelled flag | bool | 1 |
| approved flag | bool | 1 |
| tax amount | dec | 13 |
| lien flag | bool | 1 |
| country code | code | 2 |
| broker ref | str | 14 |
| vessel name | str | 40 |
| peril code | code | 4 |
| contact email | str | 80 |
| line count | int | 5 |

Owner: Underwriting team.
