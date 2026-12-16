# Iberia Storage Depot

The nightly batch picks up open iberia storage depot records and carries them into the bordereau extract.
Underwriting authority limits apply to the iberia storage depot; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| storage ref | str | 10 |
| status code | code | 3 |
| broker ref | str | 14 |
| created by | str | 12 |
| voyage ref | str | 16 |
| cancelled flag | bool | 1 |
| tax amount | dec | 13 |
| priority | int | 3 |
| expiry date | date | 8 |
| created ts | ts | 26 |
| currency code | code | 3 |
| lien flag | bool | 1 |
| cargo class | code | 4 |

Owner: Reinsurance team.
