# Emea Transit Warranty

Finance reconciles the emea transit warranty totals against the ledger at the end of each period.
Every change to a emea transit warranty is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| transit ref | str | 16 |
| line count | int | 5 |
| expiry date | date | 8 |
| voyage ref | str | 16 |
| port of discharge | str | 5 |
| approved flag | bool | 1 |
| port of loading | str | 5 |
| settlement date | date | 8 |
| reserve amount | dec | 15 |
| effective date | date | 8 |
| treaty ref | str | 12 |

Owner: Claims team.
