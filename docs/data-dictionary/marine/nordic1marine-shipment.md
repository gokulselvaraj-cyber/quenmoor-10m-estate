# Nordic1Marine Shipment

Every change to a nordic1marine shipment is written to the audit table with the user id and a timestamp.
The nightly batch picks up open nordic1marine shipment records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| marine ref | str | 12 |
| expiry date | date | 8 |
| port of discharge | str | 5 |
| created by | str | 12 |
| net amount | dec | 15 |
| vessel name | str | 40 |
| peril code | code | 4 |
| quantity | int | 9 |
| effective date | date | 8 |

Owner: Reinsurance team.
