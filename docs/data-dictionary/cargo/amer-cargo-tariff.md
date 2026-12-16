# Amer Cargo Tariff

The nightly batch picks up open amer cargo tariff records and carries them into the bordereau extract.
Underwriting authority limits apply to the amer cargo tariff; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| cargo ref | str | 12 |
| cargo class | code | 4 |
| cancelled flag | bool | 1 |
| insured name | str | 60 |
| approved flag | bool | 1 |
| remarks | str | 120 |
| lien flag | bool | 1 |
| currency code | code | 3 |
| created ts | ts | 26 |
| status code | code | 3 |
| expiry date | date | 8 |
| reserve amount | dec | 15 |

Owner: Underwriting team.
