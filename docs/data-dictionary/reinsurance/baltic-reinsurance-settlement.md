# Baltic Reinsurance Settlement

Every change to a baltic reinsurance settlement is written to the audit table with the user id and a timestamp.
Every change to a baltic reinsurance settlement is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| reinsurance ref | str | 10 |
| gross amount | dec | 15 |
| priority | int | 3 |
| treaty ref | str | 12 |
| peril code | code | 4 |
| country code | code | 2 |
| lien flag | bool | 1 |
| remarks | str | 120 |
| voyage ref | str | 16 |

Owner: Finance team.
