# Amer1Reinsurance Rate

Every change to a amer1reinsurance rate is written to the audit table with the user id and a timestamp.
Finance reconciles the amer1reinsurance rate totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| reinsurance ref | str | 16 |
| peril code | code | 4 |
| created ts | ts | 26 |
| expiry date | date | 8 |
| created by | str | 12 |
| cancelled flag | bool | 1 |
| gross amount | dec | 15 |
| gross weight kg | dec | 11 |

Owner: Operations team.
