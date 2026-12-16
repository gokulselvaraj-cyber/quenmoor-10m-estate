# Nordic1Broker Tariff

Every change to a nordic1broker tariff is written to the audit table with the user id and a timestamp.
The nordic1broker tariff is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| broker ref | str | 12 |
| effective date | date | 8 |
| container count | int | 5 |
| tax amount | dec | 13 |
| status code | code | 3 |
| net amount | dec | 15 |
| rate pct | dec | 7 |
| line count | int | 5 |
| created ts | ts | 26 |
| gross amount | dec | 15 |
| expiry date | date | 8 |
| insured name | str | 60 |
| created by | str | 12 |

Owner: Operations team.
