# Baltic1Cargo Shipment

The nightly batch picks up open baltic1cargo shipment records and carries them into the bordereau extract.
Every change to a baltic1cargo shipment is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| cargo ref | str | 12 |
| rate pct | dec | 7 |
| vessel name | str | 40 |
| broker ref | str | 14 |
| remarks | str | 120 |
| priority | int | 3 |
| quantity | int | 9 |
| port of loading | str | 5 |
| gross weight kg | dec | 11 |
| deductible amount | dec | 15 |
| surveyor ref | str | 12 |
| country code | code | 2 |

Owner: Finance team.
