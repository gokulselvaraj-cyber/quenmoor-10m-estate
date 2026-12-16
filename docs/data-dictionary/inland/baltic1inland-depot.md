# Baltic1Inland Depot

Finance reconciles the baltic1inland depot totals against the ledger at the end of each period.
The nightly batch picks up open baltic1inland depot records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| inland ref | str | 16 |
| net amount | dec | 15 |
| priority | int | 3 |
| contact email | str | 80 |
| line count | int | 5 |
| cancelled flag | bool | 1 |
| rate pct | dec | 7 |
| broker ref | str | 14 |
| gross amount | dec | 15 |
| status code | code | 3 |
| reserve amount | dec | 15 |
| voyage ref | str | 16 |

Owner: Reinsurance team.
