# Emea2Hull Shipment

The nightly batch picks up open emea2hull shipment records and carries them into the bordereau extract.
Every change to a emea2hull shipment is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| hull ref | str | 12 |
| rate pct | dec | 7 |
| created ts | ts | 26 |
| lien flag | bool | 1 |
| sum insured | dec | 15 |
| surveyor ref | str | 12 |
| updated ts | ts | 26 |
| peril code | code | 4 |
| port of discharge | str | 5 |
| cancelled flag | bool | 1 |
| approved flag | bool | 1 |
| contact email | str | 80 |
| insured name | str | 60 |

Owner: Reinsurance team.
