# Iberia Broker Exposure

Every change to a iberia broker exposure is written to the audit table with the user id and a timestamp.
The nightly batch picks up open iberia broker exposure records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| broker ref | str | 10 |
| effective date | date | 8 |
| approved flag | bool | 1 |
| lien flag | bool | 1 |
| rate pct | dec | 7 |
| quantity | int | 9 |
| port of discharge | str | 5 |
| expiry date | date | 8 |
| created ts | ts | 26 |

Owner: Operations team.
