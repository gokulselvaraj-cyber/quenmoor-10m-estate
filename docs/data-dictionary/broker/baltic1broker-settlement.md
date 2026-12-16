# Baltic1Broker Settlement

The baltic1broker settlement is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a baltic1broker settlement is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| broker ref | str | 10 |
| deductible amount | dec | 15 |
| updated ts | ts | 26 |
| port of discharge | str | 5 |
| expiry date | date | 8 |
| effective date | date | 8 |
| sum insured | dec | 15 |
| cancelled flag | bool | 1 |
| rate pct | dec | 7 |
| gross weight kg | dec | 11 |
| line count | int | 5 |
| priority | int | 3 |
| lien flag | bool | 1 |

Owner: Finance team.
