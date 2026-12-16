# Apac1Liability Ledger

Underwriting authority limits apply to the apac1liability ledger; amounts above the limit go to a referral queue.
The nightly batch picks up open apac1liability ledger records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| liability ref | str | 12 |
| contact email | str | 80 |
| updated ts | ts | 26 |
| tax amount | dec | 13 |
| cancelled flag | bool | 1 |
| expiry date | date | 8 |
| port of loading | str | 5 |
| remarks | str | 120 |

Owner: Finance team.
