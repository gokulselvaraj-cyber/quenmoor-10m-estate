# Apac1Hull Shipment

The nightly batch picks up open apac1hull shipment records and carries them into the bordereau extract.
Every change to a apac1hull shipment is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| hull ref | str | 16 |
| approved flag | bool | 1 |
| effective date | date | 8 |
| port of discharge | str | 5 |
| created by | str | 12 |
| surveyor ref | str | 12 |
| peril code | code | 4 |
| settlement date | date | 8 |
| voyage ref | str | 16 |
| reserve amount | dec | 15 |
| gross weight kg | dec | 11 |
| contact email | str | 80 |

Owner: Finance team.
