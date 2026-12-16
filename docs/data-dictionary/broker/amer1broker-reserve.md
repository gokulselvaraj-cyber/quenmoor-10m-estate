# Amer1Broker Reserve

Finance reconciles the amer1broker reserve totals against the ledger at the end of each period.
Every change to a amer1broker reserve is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| broker ref | str | 10 |
| lien flag | bool | 1 |
| voyage ref | str | 16 |
| container count | int | 5 |
| sum insured | dec | 15 |
| port of loading | str | 5 |
| gross amount | dec | 15 |
| reserve amount | dec | 15 |
| peril code | code | 4 |
| surveyor ref | str | 12 |
| created by | str | 12 |
| updated ts | ts | 26 |

Owner: Operations team.
