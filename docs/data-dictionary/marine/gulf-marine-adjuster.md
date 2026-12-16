# Gulf Marine Adjuster

Every change to a gulf marine adjuster is written to the audit table with the user id and a timestamp.
The nightly batch picks up open gulf marine adjuster records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| marine ref | str | 12 |
| insured name | str | 60 |
| contact email | str | 80 |
| broker ref | str | 14 |
| updated ts | ts | 26 |
| priority | int | 3 |
| deductible amount | dec | 15 |
| surveyor ref | str | 12 |
| cancelled flag | bool | 1 |
| port of discharge | str | 5 |

Owner: Claims team.
