# Levant2Broker Retrocession

Finance reconciles the levant2broker retrocession totals against the ledger at the end of each period.
Every change to a levant2broker retrocession is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| broker ref | str | 16 |
| container count | int | 5 |
| settlement date | date | 8 |
| voyage ref | str | 16 |
| cancelled flag | bool | 1 |
| created by | str | 12 |
| surveyor ref | str | 12 |
| approved flag | bool | 1 |
| updated ts | ts | 26 |
| tax amount | dec | 13 |
| effective date | date | 8 |

Owner: Reinsurance team.
