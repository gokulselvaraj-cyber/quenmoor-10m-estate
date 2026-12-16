# Nordic Storage Bordereau

The nightly batch picks up open nordic storage bordereau records and carries them into the bordereau extract.
Every change to a nordic storage bordereau is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| storage ref | str | 16 |
| surveyor ref | str | 12 |
| peril code | code | 4 |
| tax amount | dec | 13 |
| port of discharge | str | 5 |
| reserve amount | dec | 15 |
| broker ref | str | 14 |
| rate pct | dec | 7 |
| effective date | date | 8 |

Owner: Claims team.
