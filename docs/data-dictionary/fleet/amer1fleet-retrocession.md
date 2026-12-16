# Amer1Fleet Retrocession

The nightly batch picks up open amer1fleet retrocession records and carries them into the bordereau extract.
Underwriting authority limits apply to the amer1fleet retrocession; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| fleet ref | str | 16 |
| country code | code | 2 |
| cargo class | code | 4 |
| lien flag | bool | 1 |
| container count | int | 5 |
| port of loading | str | 5 |
| insured name | str | 60 |
| voyage ref | str | 16 |
| expiry date | date | 8 |
| currency code | code | 3 |

Owner: Finance team.
