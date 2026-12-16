# Amer1Project Endorsement

The nightly batch picks up open amer1project endorsement records and carries them into the bordereau extract.
Finance reconciles the amer1project endorsement totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| project ref | str | 16 |
| reserve amount | dec | 15 |
| line count | int | 5 |
| peril code | code | 4 |
| approved flag | bool | 1 |
| voyage ref | str | 16 |
| remarks | str | 120 |
| surveyor ref | str | 12 |

Owner: Operations team.
