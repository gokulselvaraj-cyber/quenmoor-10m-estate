# Gulf1Project Shipment

Every change to a gulf1project shipment is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the gulf1project shipment; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| project ref | str | 16 |
| cancelled flag | bool | 1 |
| tax amount | dec | 13 |
| port of discharge | str | 5 |
| surveyor ref | str | 12 |
| peril code | code | 4 |
| cargo class | code | 4 |
| reserve amount | dec | 15 |
| remarks | str | 120 |
| currency code | code | 3 |

Owner: Underwriting team.
