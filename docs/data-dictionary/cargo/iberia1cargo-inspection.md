# Iberia1Cargo Inspection

The nightly batch picks up open iberia1cargo inspection records and carries them into the bordereau extract.
Finance reconciles the iberia1cargo inspection totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| cargo ref | str | 12 |
| cancelled flag | bool | 1 |
| broker ref | str | 14 |
| approved flag | bool | 1 |
| created ts | ts | 26 |
| container count | int | 5 |
| tax amount | dec | 13 |
| contact email | str | 80 |

Owner: Operations team.
