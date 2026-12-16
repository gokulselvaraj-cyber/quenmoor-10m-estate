# Apac1Inland Shipment

Underwriting authority limits apply to the apac1inland shipment; amounts above the limit go to a referral queue.
The nightly batch picks up open apac1inland shipment records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| inland ref | str | 12 |
| country code | code | 2 |
| port of discharge | str | 5 |
| settlement date | date | 8 |
| port of loading | str | 5 |
| cancelled flag | bool | 1 |
| sum insured | dec | 15 |
| gross amount | dec | 15 |
| priority | int | 3 |
| currency code | code | 3 |
| effective date | date | 8 |
| contact email | str | 80 |
| net amount | dec | 15 |

Owner: Claims team.
