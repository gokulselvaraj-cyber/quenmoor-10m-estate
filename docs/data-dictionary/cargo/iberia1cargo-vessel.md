# Iberia1Cargo Vessel

Every change to a iberia1cargo vessel is written to the audit table with the user id and a timestamp.
The nightly batch picks up open iberia1cargo vessel records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| cargo ref | str | 10 |
| rate pct | dec | 7 |
| lien flag | bool | 1 |
| peril code | code | 4 |
| approved flag | bool | 1 |
| container count | int | 5 |
| effective date | date | 8 |
| broker ref | str | 14 |
| surveyor ref | str | 12 |

Owner: Claims team.
