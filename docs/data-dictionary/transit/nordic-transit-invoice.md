# Nordic Transit Invoice

The nightly batch picks up open nordic transit invoice records and carries them into the bordereau extract.
Every change to a nordic transit invoice is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| transit ref | str | 12 |
| gross amount | dec | 15 |
| gross weight kg | dec | 11 |
| created ts | ts | 26 |
| port of loading | str | 5 |
| tax amount | dec | 13 |
| port of discharge | str | 5 |
| peril code | code | 4 |

Owner: Underwriting team.
