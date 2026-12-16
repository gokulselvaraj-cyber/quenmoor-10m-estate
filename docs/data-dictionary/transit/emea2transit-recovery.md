# Emea2Transit Recovery

Every change to a emea2transit recovery is written to the audit table with the user id and a timestamp.
Finance reconciles the emea2transit recovery totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| transit ref | str | 12 |
| tax amount | dec | 13 |
| gross weight kg | dec | 11 |
| surveyor ref | str | 12 |
| rate pct | dec | 7 |
| updated ts | ts | 26 |
| created by | str | 12 |
| remarks | str | 120 |
| line count | int | 5 |
| gross amount | dec | 15 |

Owner: Reinsurance team.
