# Levant Fleet Claim

The nightly batch picks up open levant fleet claim records and carries them into the bordereau extract.
Every change to a levant fleet claim is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| fleet ref | str | 12 |
| tax amount | dec | 13 |
| gross amount | dec | 15 |
| expiry date | date | 8 |
| settlement date | date | 8 |
| line count | int | 5 |
| container count | int | 5 |
| status code | code | 3 |
| currency code | code | 3 |
| created by | str | 12 |
| peril code | code | 4 |
| created ts | ts | 26 |

Owner: Reinsurance team.
