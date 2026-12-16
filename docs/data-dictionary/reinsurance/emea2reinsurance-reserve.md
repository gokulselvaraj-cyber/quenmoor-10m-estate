# Emea2Reinsurance Reserve

Every change to a emea2reinsurance reserve is written to the audit table with the user id and a timestamp.
Finance reconciles the emea2reinsurance reserve totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| reinsurance ref | str | 16 |
| vessel name | str | 40 |
| lien flag | bool | 1 |
| broker ref | str | 14 |
| surveyor ref | str | 12 |
| cancelled flag | bool | 1 |
| deductible amount | dec | 15 |
| voyage ref | str | 16 |
| container count | int | 5 |
| created by | str | 12 |

Owner: Operations team.
