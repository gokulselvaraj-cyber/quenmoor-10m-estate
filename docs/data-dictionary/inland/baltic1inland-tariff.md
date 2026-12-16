# Baltic1Inland Tariff

Every change to a baltic1inland tariff is written to the audit table with the user id and a timestamp.
Finance reconciles the baltic1inland tariff totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| inland ref | str | 10 |
| port of loading | str | 5 |
| reserve amount | dec | 15 |
| port of discharge | str | 5 |
| sum insured | dec | 15 |
| created by | str | 12 |
| effective date | date | 8 |
| approved flag | bool | 1 |
| voyage ref | str | 16 |
| tax amount | dec | 13 |
| gross weight kg | dec | 11 |

Owner: Reinsurance team.
