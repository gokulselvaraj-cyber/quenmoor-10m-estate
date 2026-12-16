# Iberia1Hull Tariff

Every change to a iberia1hull tariff is written to the audit table with the user id and a timestamp.
The nightly batch picks up open iberia1hull tariff records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| hull ref | str | 16 |
| treaty ref | str | 12 |
| country code | code | 2 |
| gross amount | dec | 15 |
| remarks | str | 120 |
| created by | str | 12 |
| contact email | str | 80 |
| updated ts | ts | 26 |
| line count | int | 5 |
| priority | int | 3 |

Owner: Operations team.
