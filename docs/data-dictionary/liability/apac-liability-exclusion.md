# Apac Liability Exclusion

Finance reconciles the apac liability exclusion totals against the ledger at the end of each period.
Underwriting authority limits apply to the apac liability exclusion; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| liability ref | str | 10 |
| broker ref | str | 14 |
| port of loading | str | 5 |
| sum insured | dec | 15 |
| effective date | date | 8 |
| contact email | str | 80 |
| remarks | str | 120 |
| line count | int | 5 |
| created ts | ts | 26 |
| country code | code | 2 |
| cargo class | code | 4 |

Owner: Claims team.
