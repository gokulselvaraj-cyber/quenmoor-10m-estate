# Nordic Marine Port

The nightly batch picks up open nordic marine port records and carries them into the bordereau extract.
Finance reconciles the nordic marine port totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| marine ref | str | 12 |
| expiry date | date | 8 |
| country code | code | 2 |
| broker ref | str | 14 |
| vessel name | str | 40 |
| deductible amount | dec | 15 |
| line count | int | 5 |
| cancelled flag | bool | 1 |
| voyage ref | str | 16 |

Owner: Claims team.
