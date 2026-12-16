# Amer1Broker Vessel

Finance reconciles the amer1broker vessel totals against the ledger at the end of each period.
Every change to a amer1broker vessel is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| broker ref | str | 10 |
| country code | code | 2 |
| tax amount | dec | 13 |
| remarks | str | 120 |
| effective date | date | 8 |
| deductible amount | dec | 15 |
| expiry date | date | 8 |
| gross amount | dec | 15 |
| quantity | int | 9 |

Owner: Operations team.
