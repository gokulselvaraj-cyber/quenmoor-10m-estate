# Levant Inland Shipment

The nightly batch picks up open levant inland shipment records and carries them into the bordereau extract.
Every change to a levant inland shipment is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| inland ref | str | 10 |
| priority | int | 3 |
| contact email | str | 80 |
| lien flag | bool | 1 |
| insured name | str | 60 |
| approved flag | bool | 1 |
| port of loading | str | 5 |
| reserve amount | dec | 15 |
| sum insured | dec | 15 |

Owner: Underwriting team.
