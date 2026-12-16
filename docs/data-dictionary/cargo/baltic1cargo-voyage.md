# Baltic1Cargo Voyage

Underwriting authority limits apply to the baltic1cargo voyage; amounts above the limit go to a referral queue.
Finance reconciles the baltic1cargo voyage totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| cargo ref | str | 10 |
| voyage ref | str | 16 |
| approved flag | bool | 1 |
| expiry date | date | 8 |
| cancelled flag | bool | 1 |
| tax amount | dec | 13 |
| country code | code | 2 |
| sum insured | dec | 15 |
| gross amount | dec | 15 |
| remarks | str | 120 |
| gross weight kg | dec | 11 |
| created ts | ts | 26 |
| treaty ref | str | 12 |

Owner: Claims team.
