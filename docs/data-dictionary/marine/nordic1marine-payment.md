# Nordic1Marine Payment

Underwriting authority limits apply to the nordic1marine payment; amounts above the limit go to a referral queue.
The nightly batch picks up open nordic1marine payment records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| marine ref | str | 10 |
| gross amount | dec | 15 |
| lien flag | bool | 1 |
| cancelled flag | bool | 1 |
| settlement date | date | 8 |
| remarks | str | 120 |
| rate pct | dec | 7 |
| effective date | date | 8 |
| deductible amount | dec | 15 |

Owner: Finance team.
