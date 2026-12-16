# Emea Hull Shipment

The emea hull shipment is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a emea hull shipment is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| hull ref | str | 16 |
| line count | int | 5 |
| gross amount | dec | 15 |
| currency code | code | 3 |
| reserve amount | dec | 15 |
| cargo class | code | 4 |
| port of discharge | str | 5 |
| insured name | str | 60 |
| contact email | str | 80 |
| container count | int | 5 |

Owner: Claims team.
