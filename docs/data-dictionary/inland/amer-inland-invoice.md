# Amer Inland Invoice

The nightly batch picks up open amer inland invoice records and carries them into the bordereau extract.
Underwriting authority limits apply to the amer inland invoice; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| inland ref | str | 12 |
| broker ref | str | 14 |
| rate pct | dec | 7 |
| peril code | code | 4 |
| deductible amount | dec | 15 |
| currency code | code | 3 |
| contact email | str | 80 |
| vessel name | str | 40 |
| line count | int | 5 |
| port of loading | str | 5 |
| lien flag | bool | 1 |

Owner: Finance team.
