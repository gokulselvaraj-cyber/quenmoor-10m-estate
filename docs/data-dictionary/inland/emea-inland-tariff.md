# Emea Inland Tariff

Finance reconciles the emea inland tariff totals against the ledger at the end of each period.
Every change to a emea inland tariff is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| inland ref | str | 10 |
| broker ref | str | 14 |
| port of loading | str | 5 |
| settlement date | date | 8 |
| tax amount | dec | 13 |
| port of discharge | str | 5 |
| status code | code | 3 |
| reserve amount | dec | 15 |
| expiry date | date | 8 |
| sum insured | dec | 15 |

Owner: Operations team.
