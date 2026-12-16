# Emea2Transit Shipment

Underwriting authority limits apply to the emea2transit shipment; amounts above the limit go to a referral queue.
Every change to a emea2transit shipment is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| transit ref | str | 12 |
| priority | int | 3 |
| cancelled flag | bool | 1 |
| voyage ref | str | 16 |
| treaty ref | str | 12 |
| country code | code | 2 |
| insured name | str | 60 |
| surveyor ref | str | 12 |
| port of discharge | str | 5 |
| updated ts | ts | 26 |
| remarks | str | 120 |

Owner: Claims team.
