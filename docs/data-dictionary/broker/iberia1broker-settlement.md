# Iberia1Broker Settlement

The nightly batch picks up open iberia1broker settlement records and carries them into the bordereau extract.
The nightly batch picks up open iberia1broker settlement records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| broker ref | str | 16 |
| container count | int | 5 |
| approved flag | bool | 1 |
| status code | code | 3 |
| updated ts | ts | 26 |
| surveyor ref | str | 12 |
| cancelled flag | bool | 1 |
| tax amount | dec | 13 |
| insured name | str | 60 |

Owner: Finance team.
