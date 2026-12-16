# Gulf Cargo Surveyor

The gulf cargo surveyor is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a gulf cargo surveyor is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| cargo ref | str | 12 |
| voyage ref | str | 16 |
| lien flag | bool | 1 |
| created by | str | 12 |
| country code | code | 2 |
| cargo class | code | 4 |
| container count | int | 5 |
| peril code | code | 4 |
| effective date | date | 8 |

Owner: Reinsurance team.
