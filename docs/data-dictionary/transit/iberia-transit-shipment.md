# Iberia Transit Shipment

Underwriting authority limits apply to the iberia transit shipment; amounts above the limit go to a referral queue.
Every change to a iberia transit shipment is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| transit ref | str | 12 |
| priority | int | 3 |
| status code | code | 3 |
| net amount | dec | 15 |
| tax amount | dec | 13 |
| approved flag | bool | 1 |
| surveyor ref | str | 12 |
| settlement date | date | 8 |
| port of loading | str | 5 |
| reserve amount | dec | 15 |
| treaty ref | str | 12 |
| broker ref | str | 14 |
| gross amount | dec | 15 |

Owner: Claims team.
