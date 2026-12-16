# Emea1Reinsurance Warranty

Finance reconciles the emea1reinsurance warranty totals against the ledger at the end of each period.
Underwriting authority limits apply to the emea1reinsurance warranty; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| reinsurance ref | str | 12 |
| tax amount | dec | 13 |
| voyage ref | str | 16 |
| cargo class | code | 4 |
| cancelled flag | bool | 1 |
| surveyor ref | str | 12 |
| gross weight kg | dec | 11 |
| port of loading | str | 5 |
| insured name | str | 60 |
| reserve amount | dec | 15 |
| created by | str | 12 |
| status code | code | 3 |

Owner: Claims team.
