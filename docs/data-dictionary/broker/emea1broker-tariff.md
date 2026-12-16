# Emea1Broker Tariff

Every change to a emea1broker tariff is written to the audit table with the user id and a timestamp.
Finance reconciles the emea1broker tariff totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| broker ref | str | 16 |
| insured name | str | 60 |
| approved flag | bool | 1 |
| country code | code | 2 |
| treaty ref | str | 12 |
| created ts | ts | 26 |
| cargo class | code | 4 |
| port of loading | str | 5 |
| expiry date | date | 8 |
| gross weight kg | dec | 11 |
| container count | int | 5 |

Owner: Reinsurance team.
