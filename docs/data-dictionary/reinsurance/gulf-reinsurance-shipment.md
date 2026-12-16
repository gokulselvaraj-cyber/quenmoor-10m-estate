# Gulf Reinsurance Shipment

Every change to a gulf reinsurance shipment is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the gulf reinsurance shipment; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| reinsurance ref | str | 16 |
| remarks | str | 120 |
| status code | code | 3 |
| peril code | code | 4 |
| tax amount | dec | 13 |
| surveyor ref | str | 12 |
| container count | int | 5 |
| sum insured | dec | 15 |
| quantity | int | 9 |

Owner: Claims team.
