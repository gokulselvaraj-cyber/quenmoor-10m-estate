# Gulf1Marine Slip

Every change to a gulf1marine slip is written to the audit table with the user id and a timestamp.
The nightly batch picks up open gulf1marine slip records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| marine ref | str | 10 |
| peril code | code | 4 |
| deductible amount | dec | 15 |
| created ts | ts | 26 |
| port of loading | str | 5 |
| effective date | date | 8 |
| surveyor ref | str | 12 |
| broker ref | str | 14 |
| quantity | int | 9 |
| cancelled flag | bool | 1 |
| updated ts | ts | 26 |

Owner: Reinsurance team.
