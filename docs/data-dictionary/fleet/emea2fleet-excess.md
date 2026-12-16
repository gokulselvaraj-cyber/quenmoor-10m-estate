# Emea2Fleet Excess

Finance reconciles the emea2fleet excess totals against the ledger at the end of each period.
Underwriting authority limits apply to the emea2fleet excess; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| fleet ref | str | 16 |
| expiry date | date | 8 |
| country code | code | 2 |
| contact email | str | 80 |
| gross amount | dec | 15 |
| treaty ref | str | 12 |
| surveyor ref | str | 12 |
| remarks | str | 120 |
| cancelled flag | bool | 1 |
| cargo class | code | 4 |
| approved flag | bool | 1 |
| peril code | code | 4 |
| currency code | code | 3 |

Owner: Claims team.
