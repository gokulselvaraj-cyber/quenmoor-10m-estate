# Baltic1Broker Tariff

Every change to a baltic1broker tariff is written to the audit table with the user id and a timestamp.
Finance reconciles the baltic1broker tariff totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| broker ref | str | 12 |
| tax amount | dec | 13 |
| rate pct | dec | 7 |
| line count | int | 5 |
| gross amount | dec | 15 |
| priority | int | 3 |
| surveyor ref | str | 12 |
| effective date | date | 8 |
| country code | code | 2 |
| port of discharge | str | 5 |
| created ts | ts | 26 |
| gross weight kg | dec | 11 |

Owner: Operations team.
