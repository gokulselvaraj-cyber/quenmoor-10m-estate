# Amer1Fleet Salvage

The nightly batch picks up open amer1fleet salvage records and carries them into the bordereau extract.
Every change to a amer1fleet salvage is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| fleet ref | str | 16 |
| currency code | code | 3 |
| port of loading | str | 5 |
| surveyor ref | str | 12 |
| expiry date | date | 8 |
| updated ts | ts | 26 |
| vessel name | str | 40 |
| lien flag | bool | 1 |
| tax amount | dec | 13 |
| peril code | code | 4 |

Owner: Reinsurance team.
