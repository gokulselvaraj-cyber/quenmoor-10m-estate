# Amer Broker Cession

Every change to a amer broker cession is written to the audit table with the user id and a timestamp.
The nightly batch picks up open amer broker cession records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| broker ref | str | 16 |
| line count | int | 5 |
| voyage ref | str | 16 |
| expiry date | date | 8 |
| created by | str | 12 |
| quantity | int | 9 |
| reserve amount | dec | 15 |
| surveyor ref | str | 12 |
| port of discharge | str | 5 |

Owner: Underwriting team.
