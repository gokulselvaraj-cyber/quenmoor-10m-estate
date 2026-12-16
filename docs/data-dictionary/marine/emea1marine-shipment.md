# Emea1Marine Shipment

The nightly batch picks up open emea1marine shipment records and carries them into the bordereau extract.
Every change to a emea1marine shipment is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| marine ref | str | 16 |
| port of loading | str | 5 |
| created ts | ts | 26 |
| lien flag | bool | 1 |
| reserve amount | dec | 15 |
| created by | str | 12 |
| insured name | str | 60 |
| port of discharge | str | 5 |
| rate pct | dec | 7 |
| priority | int | 3 |
| line count | int | 5 |
| treaty ref | str | 12 |
| cancelled flag | bool | 1 |

Owner: Operations team.
