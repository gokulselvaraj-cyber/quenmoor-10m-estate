# Iberia1Reinsurance Tariff

The nightly batch picks up open iberia1reinsurance tariff records and carries them into the bordereau extract.
Every change to a iberia1reinsurance tariff is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| reinsurance ref | str | 16 |
| line count | int | 5 |
| created by | str | 12 |
| cancelled flag | bool | 1 |
| country code | code | 2 |
| created ts | ts | 26 |
| container count | int | 5 |
| insured name | str | 60 |
| treaty ref | str | 12 |

Owner: Finance team.
