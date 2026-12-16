# Baltic1Cargo Statement

The baltic1cargo statement is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a baltic1cargo statement is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| cargo ref | str | 10 |
| peril code | code | 4 |
| line count | int | 5 |
| reserve amount | dec | 15 |
| broker ref | str | 14 |
| port of loading | str | 5 |
| lien flag | bool | 1 |
| approved flag | bool | 1 |
| effective date | date | 8 |
| settlement date | date | 8 |

Owner: Reinsurance team.
