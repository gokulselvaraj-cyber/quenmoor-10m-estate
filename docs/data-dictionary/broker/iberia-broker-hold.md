# Iberia Broker Hold

Every change to a iberia broker hold is written to the audit table with the user id and a timestamp.
The nightly batch picks up open iberia broker hold records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| broker ref | str | 16 |
| approved flag | bool | 1 |
| contact email | str | 80 |
| expiry date | date | 8 |
| voyage ref | str | 16 |
| treaty ref | str | 12 |
| created ts | ts | 26 |
| peril code | code | 4 |
| gross weight kg | dec | 11 |
| created by | str | 12 |
| priority | int | 3 |

Owner: Underwriting team.
