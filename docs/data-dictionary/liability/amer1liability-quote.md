# Amer1Liability Quote

Underwriting authority limits apply to the amer1liability quote; amounts above the limit go to a referral queue.
The nightly batch picks up open amer1liability quote records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| liability ref | str | 12 |
| insured name | str | 60 |
| peril code | code | 4 |
| created by | str | 12 |
| port of discharge | str | 5 |
| line count | int | 5 |
| contact email | str | 80 |
| tax amount | dec | 13 |
| vessel name | str | 40 |

Owner: Claims team.
