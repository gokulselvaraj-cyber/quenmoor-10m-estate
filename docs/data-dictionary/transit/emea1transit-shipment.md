# Emea1Transit Shipment

Finance reconciles the emea1transit shipment totals against the ledger at the end of each period.
The nightly batch picks up open emea1transit shipment records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| transit ref | str | 12 |
| reserve amount | dec | 15 |
| priority | int | 3 |
| insured name | str | 60 |
| sum insured | dec | 15 |
| settlement date | date | 8 |
| status code | code | 3 |
| contact email | str | 80 |
| broker ref | str | 14 |
| lien flag | bool | 1 |
| port of discharge | str | 5 |
| treaty ref | str | 12 |

Owner: Claims team.
