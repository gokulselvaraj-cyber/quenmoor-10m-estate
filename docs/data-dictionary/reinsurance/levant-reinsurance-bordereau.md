# Levant Reinsurance Bordereau

The levant reinsurance bordereau is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open levant reinsurance bordereau records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| reinsurance ref | str | 16 |
| lien flag | bool | 1 |
| approved flag | bool | 1 |
| currency code | code | 3 |
| effective date | date | 8 |
| broker ref | str | 14 |
| cargo class | code | 4 |
| port of loading | str | 5 |
| created ts | ts | 26 |
| voyage ref | str | 16 |
| contact email | str | 80 |
| rate pct | dec | 7 |

Owner: Claims team.
