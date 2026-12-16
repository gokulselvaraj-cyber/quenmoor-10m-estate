# Emea2Liability Statement

Finance reconciles the emea2liability statement totals against the ledger at the end of each period.
Underwriting authority limits apply to the emea2liability statement; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| liability ref | str | 16 |
| created by | str | 12 |
| cargo class | code | 4 |
| sum insured | dec | 15 |
| gross amount | dec | 15 |
| insured name | str | 60 |
| lien flag | bool | 1 |
| status code | code | 3 |
| contact email | str | 80 |
| country code | code | 2 |
| gross weight kg | dec | 11 |
| surveyor ref | str | 12 |

Owner: Finance team.
