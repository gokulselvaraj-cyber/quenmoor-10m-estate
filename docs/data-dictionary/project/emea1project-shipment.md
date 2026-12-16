# Emea1Project Shipment

Underwriting authority limits apply to the emea1project shipment; amounts above the limit go to a referral queue.
The nightly batch picks up open emea1project shipment records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| project ref | str | 12 |
| updated ts | ts | 26 |
| status code | code | 3 |
| settlement date | date | 8 |
| contact email | str | 80 |
| currency code | code | 3 |
| line count | int | 5 |
| insured name | str | 60 |
| cancelled flag | bool | 1 |
| gross amount | dec | 15 |
| created by | str | 12 |

Owner: Underwriting team.
