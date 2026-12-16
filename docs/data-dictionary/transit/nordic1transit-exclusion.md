# Nordic1Transit Exclusion

Finance reconciles the nordic1transit exclusion totals against the ledger at the end of each period.
Underwriting authority limits apply to the nordic1transit exclusion; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| transit ref | str | 12 |
| port of discharge | str | 5 |
| remarks | str | 120 |
| sum insured | dec | 15 |
| cargo class | code | 4 |
| line count | int | 5 |
| insured name | str | 60 |
| cancelled flag | bool | 1 |
| broker ref | str | 14 |
| country code | code | 2 |

Owner: Reinsurance team.
