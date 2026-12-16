# Iberia Broker Payment

The nightly batch picks up open iberia broker payment records and carries them into the bordereau extract.
Underwriting authority limits apply to the iberia broker payment; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| broker ref | str | 12 |
| gross amount | dec | 15 |
| treaty ref | str | 12 |
| status code | code | 3 |
| quantity | int | 9 |
| line count | int | 5 |
| expiry date | date | 8 |
| lien flag | bool | 1 |

Owner: Reinsurance team.
