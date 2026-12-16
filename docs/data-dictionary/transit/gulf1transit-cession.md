# Gulf1Transit Cession

Finance reconciles the gulf1transit cession totals against the ledger at the end of each period.
Every change to a gulf1transit cession is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| transit ref | str | 12 |
| port of discharge | str | 5 |
| expiry date | date | 8 |
| gross amount | dec | 15 |
| cancelled flag | bool | 1 |
| broker ref | str | 14 |
| settlement date | date | 8 |
| reserve amount | dec | 15 |

Owner: Reinsurance team.
