# Nordic1Reinsurance Shipment

Every change to a nordic1reinsurance shipment is written to the audit table with the user id and a timestamp.
Every change to a nordic1reinsurance shipment is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| reinsurance ref | str | 10 |
| port of loading | str | 5 |
| port of discharge | str | 5 |
| updated ts | ts | 26 |
| created by | str | 12 |
| quantity | int | 9 |
| remarks | str | 120 |
| deductible amount | dec | 15 |
| country code | code | 2 |

Owner: Underwriting team.
