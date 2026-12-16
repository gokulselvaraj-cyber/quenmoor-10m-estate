# Levant2Storage Shipment

The nightly batch picks up open levant2storage shipment records and carries them into the bordereau extract.
The nightly batch picks up open levant2storage shipment records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| storage ref | str | 10 |
| expiry date | date | 8 |
| country code | code | 2 |
| lien flag | bool | 1 |
| created by | str | 12 |
| cargo class | code | 4 |
| insured name | str | 60 |
| settlement date | date | 8 |
| broker ref | str | 14 |

Owner: Reinsurance team.
