# Apac Marine Ledger

Underwriting authority limits apply to the apac marine ledger; amounts above the limit go to a referral queue.
Finance reconciles the apac marine ledger totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| marine ref | str | 10 |
| gross amount | dec | 15 |
| sum insured | dec | 15 |
| approved flag | bool | 1 |
| status code | code | 3 |
| contact email | str | 80 |
| cancelled flag | bool | 1 |
| insured name | str | 60 |
| broker ref | str | 14 |
| cargo class | code | 4 |
| voyage ref | str | 16 |

Owner: Underwriting team.
