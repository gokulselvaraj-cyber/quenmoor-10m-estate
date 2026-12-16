# Amer Broker Inspection

Finance reconciles the amer broker inspection totals against the ledger at the end of each period.
The nightly batch picks up open amer broker inspection records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| broker ref | str | 16 |
| remarks | str | 120 |
| gross weight kg | dec | 11 |
| updated ts | ts | 26 |
| contact email | str | 80 |
| container count | int | 5 |
| country code | code | 2 |
| expiry date | date | 8 |
| peril code | code | 4 |
| quantity | int | 9 |
| effective date | date | 8 |
| port of loading | str | 5 |
| rate pct | dec | 7 |

Owner: Finance team.
