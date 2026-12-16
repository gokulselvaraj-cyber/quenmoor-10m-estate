# Apac1Transit Shipment

Underwriting authority limits apply to the apac1transit shipment; amounts above the limit go to a referral queue.
The nightly batch picks up open apac1transit shipment records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| transit ref | str | 16 |
| lien flag | bool | 1 |
| status code | code | 3 |
| contact email | str | 80 |
| port of discharge | str | 5 |
| created ts | ts | 26 |
| remarks | str | 120 |
| sum insured | dec | 15 |
| peril code | code | 4 |
| created by | str | 12 |

Owner: Underwriting team.
