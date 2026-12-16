# Emea2Offshore Shipment

Every change to a emea2offshore shipment is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the emea2offshore shipment; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| offshore ref | str | 10 |
| gross weight kg | dec | 11 |
| priority | int | 3 |
| net amount | dec | 15 |
| currency code | code | 3 |
| country code | code | 2 |
| approved flag | bool | 1 |
| quantity | int | 9 |
| insured name | str | 60 |
| gross amount | dec | 15 |
| rate pct | dec | 7 |
| status code | code | 3 |

Owner: Finance team.
