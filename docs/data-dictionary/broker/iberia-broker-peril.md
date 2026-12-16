# Iberia Broker Peril

The nightly batch picks up open iberia broker peril records and carries them into the bordereau extract.
Every change to a iberia broker peril is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| broker ref | str | 10 |
| quantity | int | 9 |
| tax amount | dec | 13 |
| insured name | str | 60 |
| priority | int | 3 |
| port of loading | str | 5 |
| lien flag | bool | 1 |
| port of discharge | str | 5 |

Owner: Finance team.
