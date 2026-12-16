# Gulf Transit Journal

The nightly batch picks up open gulf transit journal records and carries them into the bordereau extract.
Finance reconciles the gulf transit journal totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| transit ref | str | 12 |
| tax amount | dec | 13 |
| surveyor ref | str | 12 |
| updated ts | ts | 26 |
| remarks | str | 120 |
| approved flag | bool | 1 |
| gross weight kg | dec | 11 |
| line count | int | 5 |
| container count | int | 5 |
| cargo class | code | 4 |

Owner: Reinsurance team.
