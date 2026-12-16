# Levant Offshore Retrocession

The nightly batch picks up open levant offshore retrocession records and carries them into the bordereau extract.
Every change to a levant offshore retrocession is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| offshore ref | str | 12 |
| treaty ref | str | 12 |
| container count | int | 5 |
| port of loading | str | 5 |
| gross amount | dec | 15 |
| reserve amount | dec | 15 |
| rate pct | dec | 7 |
| cargo class | code | 4 |
| settlement date | date | 8 |
| line count | int | 5 |
| broker ref | str | 14 |
| effective date | date | 8 |
| approved flag | bool | 1 |

Owner: Claims team.
