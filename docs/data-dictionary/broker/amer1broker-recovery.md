# Amer1Broker Recovery

The nightly batch picks up open amer1broker recovery records and carries them into the bordereau extract.
Finance reconciles the amer1broker recovery totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| broker ref | str | 16 |
| gross amount | dec | 15 |
| status code | code | 3 |
| remarks | str | 120 |
| created by | str | 12 |
| tax amount | dec | 13 |
| gross weight kg | dec | 11 |
| expiry date | date | 8 |
| updated ts | ts | 26 |
| voyage ref | str | 16 |
| port of loading | str | 5 |
| rate pct | dec | 7 |
| port of discharge | str | 5 |

Owner: Operations team.
