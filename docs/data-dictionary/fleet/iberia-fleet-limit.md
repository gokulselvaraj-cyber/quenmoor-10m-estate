# Iberia Fleet Limit

Every change to a iberia fleet limit is written to the audit table with the user id and a timestamp.
The nightly batch picks up open iberia fleet limit records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| fleet ref | str | 10 |
| tax amount | dec | 13 |
| quantity | int | 9 |
| effective date | date | 8 |
| contact email | str | 80 |
| lien flag | bool | 1 |
| approved flag | bool | 1 |
| priority | int | 3 |
| updated ts | ts | 26 |
| vessel name | str | 40 |
| broker ref | str | 14 |
| line count | int | 5 |

Owner: Reinsurance team.
