# Nordic1Liability Allocation

Underwriting authority limits apply to the nordic1liability allocation; amounts above the limit go to a referral queue.
The nightly batch picks up open nordic1liability allocation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| liability ref | str | 12 |
| port of loading | str | 5 |
| country code | code | 2 |
| created by | str | 12 |
| lien flag | bool | 1 |
| line count | int | 5 |
| cancelled flag | bool | 1 |
| insured name | str | 60 |
| effective date | date | 8 |

Owner: Claims team.
