# Gulf Project Premium

Every change to a gulf project premium is written to the audit table with the user id and a timestamp.
The nightly batch picks up open gulf project premium records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| project ref | str | 10 |
| country code | code | 2 |
| gross weight kg | dec | 11 |
| gross amount | dec | 15 |
| remarks | str | 120 |
| reserve amount | dec | 15 |
| created ts | ts | 26 |
| line count | int | 5 |
| vessel name | str | 40 |

Owner: Operations team.
