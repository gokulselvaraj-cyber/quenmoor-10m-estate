# Iberia1Reinsurance Shipment

The nightly batch picks up open iberia1reinsurance shipment records and carries them into the bordereau extract.
Every change to a iberia1reinsurance shipment is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| reinsurance ref | str | 16 |
| sum insured | dec | 15 |
| expiry date | date | 8 |
| remarks | str | 120 |
| deductible amount | dec | 15 |
| container count | int | 5 |
| cancelled flag | bool | 1 |
| port of discharge | str | 5 |
| currency code | code | 3 |
| created by | str | 12 |
| cargo class | code | 4 |
| broker ref | str | 14 |

Owner: Underwriting team.
