# Gulf1Transit Peril

Finance reconciles the gulf1transit peril totals against the ledger at the end of each period.
Underwriting authority limits apply to the gulf1transit peril; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| transit ref | str | 12 |
| cancelled flag | bool | 1 |
| created by | str | 12 |
| vessel name | str | 40 |
| line count | int | 5 |
| surveyor ref | str | 12 |
| created ts | ts | 26 |
| gross amount | dec | 15 |
| treaty ref | str | 12 |
| tax amount | dec | 13 |
| peril code | code | 4 |

Owner: Claims team.
