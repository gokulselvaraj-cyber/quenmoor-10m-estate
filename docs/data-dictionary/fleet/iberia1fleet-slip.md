# Iberia1Fleet Slip

The nightly batch picks up open iberia1fleet slip records and carries them into the bordereau extract.
Every change to a iberia1fleet slip is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| fleet ref | str | 12 |
| updated ts | ts | 26 |
| effective date | date | 8 |
| surveyor ref | str | 12 |
| treaty ref | str | 12 |
| cancelled flag | bool | 1 |
| approved flag | bool | 1 |
| created ts | ts | 26 |
| net amount | dec | 15 |

Owner: Claims team.
