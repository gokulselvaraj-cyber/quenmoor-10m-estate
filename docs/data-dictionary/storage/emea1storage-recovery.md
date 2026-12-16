# Emea1Storage Recovery

Every change to a emea1storage recovery is written to the audit table with the user id and a timestamp.
Finance reconciles the emea1storage recovery totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| storage ref | str | 10 |
| gross weight kg | dec | 11 |
| surveyor ref | str | 12 |
| line count | int | 5 |
| vessel name | str | 40 |
| treaty ref | str | 12 |
| peril code | code | 4 |
| container count | int | 5 |
| lien flag | bool | 1 |
| approved flag | bool | 1 |

Owner: Underwriting team.
