# Marine Shipment

Underwriting authority limits apply to the marine shipment; amounts above the limit go to a referral queue.
Every change to a marine shipment is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| marine ref | str | 10 |
| priority | int | 3 |
| sum insured | dec | 15 |
| gross amount | dec | 15 |
| broker ref | str | 14 |
| approved flag | bool | 1 |
| line count | int | 5 |
| created ts | ts | 26 |
| peril code | code | 4 |
| remarks | str | 120 |
| country code | code | 2 |
| gross weight kg | dec | 11 |

Owner: Claims team.
