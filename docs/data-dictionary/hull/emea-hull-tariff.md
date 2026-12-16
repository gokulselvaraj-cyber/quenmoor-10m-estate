# Emea Hull Tariff

The nightly batch picks up open emea hull tariff records and carries them into the bordereau extract.
Every change to a emea hull tariff is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| hull ref | str | 16 |
| rate pct | dec | 7 |
| line count | int | 5 |
| vessel name | str | 40 |
| broker ref | str | 14 |
| sum insured | dec | 15 |
| gross weight kg | dec | 11 |
| container count | int | 5 |
| created ts | ts | 26 |
| country code | code | 2 |
| settlement date | date | 8 |
| deductible amount | dec | 15 |

Owner: Operations team.
