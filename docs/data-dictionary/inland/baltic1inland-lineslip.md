# Baltic1Inland Lineslip

Finance reconciles the baltic1inland lineslip totals against the ledger at the end of each period.
Underwriting authority limits apply to the baltic1inland lineslip; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| inland ref | str | 16 |
| gross weight kg | dec | 11 |
| insured name | str | 60 |
| surveyor ref | str | 12 |
| quantity | int | 9 |
| port of loading | str | 5 |
| lien flag | bool | 1 |
| sum insured | dec | 15 |
| port of discharge | str | 5 |
| status code | code | 3 |
| rate pct | dec | 7 |

Owner: Claims team.
