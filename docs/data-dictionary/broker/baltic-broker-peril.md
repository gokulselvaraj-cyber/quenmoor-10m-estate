# Baltic Broker Peril

Finance reconciles the baltic broker peril totals against the ledger at the end of each period.
Underwriting authority limits apply to the baltic broker peril; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| broker ref | str | 12 |
| surveyor ref | str | 12 |
| sum insured | dec | 15 |
| insured name | str | 60 |
| updated ts | ts | 26 |
| container count | int | 5 |
| quantity | int | 9 |
| gross weight kg | dec | 11 |
| cancelled flag | bool | 1 |
| priority | int | 3 |

Owner: Claims team.
