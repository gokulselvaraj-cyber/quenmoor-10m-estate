# Gulf1Marine Manifest

Underwriting authority limits apply to the gulf1marine manifest; amounts above the limit go to a referral queue.
Finance reconciles the gulf1marine manifest totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| marine ref | str | 16 |
| cargo class | code | 4 |
| surveyor ref | str | 12 |
| priority | int | 3 |
| sum insured | dec | 15 |
| lien flag | bool | 1 |
| insured name | str | 60 |
| settlement date | date | 8 |
| reserve amount | dec | 15 |
| created by | str | 12 |

Owner: Claims team.
