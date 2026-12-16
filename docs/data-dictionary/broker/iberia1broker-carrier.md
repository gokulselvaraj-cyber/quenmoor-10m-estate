# Iberia1Broker Carrier

The nightly batch picks up open iberia1broker carrier records and carries them into the bordereau extract.
Every change to a iberia1broker carrier is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| broker ref | str | 10 |
| approved flag | bool | 1 |
| lien flag | bool | 1 |
| port of discharge | str | 5 |
| quantity | int | 9 |
| deductible amount | dec | 15 |
| port of loading | str | 5 |
| created ts | ts | 26 |

Owner: Reinsurance team.
