# Iberia1Liability Settlement

The nightly batch picks up open iberia1liability settlement records and carries them into the bordereau extract.
Every change to a iberia1liability settlement is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| liability ref | str | 12 |
| priority | int | 3 |
| gross amount | dec | 15 |
| broker ref | str | 14 |
| updated ts | ts | 26 |
| insured name | str | 60 |
| settlement date | date | 8 |
| contact email | str | 80 |
| port of loading | str | 5 |
| sum insured | dec | 15 |

Owner: Claims team.
