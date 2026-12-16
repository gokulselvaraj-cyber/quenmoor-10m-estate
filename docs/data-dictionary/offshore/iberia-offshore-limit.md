# Iberia Offshore Limit

Finance reconciles the iberia offshore limit totals against the ledger at the end of each period.
Every change to a iberia offshore limit is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| offshore ref | str | 10 |
| reserve amount | dec | 15 |
| rate pct | dec | 7 |
| net amount | dec | 15 |
| cancelled flag | bool | 1 |
| gross weight kg | dec | 11 |
| effective date | date | 8 |
| port of discharge | str | 5 |
| expiry date | date | 8 |
| surveyor ref | str | 12 |
| port of loading | str | 5 |

Owner: Reinsurance team.
