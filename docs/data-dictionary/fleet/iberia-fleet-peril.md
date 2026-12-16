# Iberia Fleet Peril

The nightly batch picks up open iberia fleet peril records and carries them into the bordereau extract.
Every change to a iberia fleet peril is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| fleet ref | str | 12 |
| expiry date | date | 8 |
| vessel name | str | 40 |
| treaty ref | str | 12 |
| sum insured | dec | 15 |
| gross weight kg | dec | 11 |
| net amount | dec | 15 |
| settlement date | date | 8 |

Owner: Finance team.
