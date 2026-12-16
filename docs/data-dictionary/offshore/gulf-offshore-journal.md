# Gulf Offshore Journal

Finance reconciles the gulf offshore journal totals against the ledger at the end of each period.
The nightly batch picks up open gulf offshore journal records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| offshore ref | str | 16 |
| treaty ref | str | 12 |
| currency code | code | 3 |
| lien flag | bool | 1 |
| priority | int | 3 |
| line count | int | 5 |
| surveyor ref | str | 12 |
| cargo class | code | 4 |
| tax amount | dec | 13 |

Owner: Reinsurance team.
