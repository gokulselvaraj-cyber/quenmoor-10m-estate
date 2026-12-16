# Amer1Liability Reconciliation

The amer1liability reconciliation is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a amer1liability reconciliation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| liability ref | str | 16 |
| settlement date | date | 8 |
| port of discharge | str | 5 |
| container count | int | 5 |
| contact email | str | 80 |
| lien flag | bool | 1 |
| effective date | date | 8 |
| updated ts | ts | 26 |
| broker ref | str | 14 |
| rate pct | dec | 7 |
| country code | code | 2 |
| cargo class | code | 4 |
| status code | code | 3 |

Owner: Reinsurance team.
