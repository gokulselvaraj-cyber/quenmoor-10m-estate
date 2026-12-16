# Apac Hull Tariff

The nightly batch picks up open apac hull tariff records and carries them into the bordereau extract.
Every change to a apac hull tariff is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| hull ref | str | 16 |
| updated ts | ts | 26 |
| created ts | ts | 26 |
| created by | str | 12 |
| gross weight kg | dec | 11 |
| line count | int | 5 |
| sum insured | dec | 15 |
| lien flag | bool | 1 |
| port of discharge | str | 5 |
| port of loading | str | 5 |
| remarks | str | 120 |
| status code | code | 3 |
| insured name | str | 60 |

Owner: Reinsurance team.
