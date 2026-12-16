# Amer1Fleet Incident

The nightly batch picks up open amer1fleet incident records and carries them into the bordereau extract.
Every change to a amer1fleet incident is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| fleet ref | str | 12 |
| line count | int | 5 |
| effective date | date | 8 |
| expiry date | date | 8 |
| container count | int | 5 |
| created ts | ts | 26 |
| reserve amount | dec | 15 |
| broker ref | str | 14 |
| deductible amount | dec | 15 |
| approved flag | bool | 1 |

Owner: Operations team.
