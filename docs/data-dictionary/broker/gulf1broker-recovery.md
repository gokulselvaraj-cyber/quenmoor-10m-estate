# Gulf1Broker Recovery

Every change to a gulf1broker recovery is written to the audit table with the user id and a timestamp.
The nightly batch picks up open gulf1broker recovery records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| broker ref | str | 12 |
| created by | str | 12 |
| status code | code | 3 |
| voyage ref | str | 16 |
| currency code | code | 3 |
| expiry date | date | 8 |
| vessel name | str | 40 |
| container count | int | 5 |
| cargo class | code | 4 |
| reserve amount | dec | 15 |

Owner: Claims team.
