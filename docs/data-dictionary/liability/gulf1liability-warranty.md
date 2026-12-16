# Gulf1Liability Warranty

Underwriting authority limits apply to the gulf1liability warranty; amounts above the limit go to a referral queue.
Finance reconciles the gulf1liability warranty totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| liability ref | str | 16 |
| remarks | str | 120 |
| sum insured | dec | 15 |
| country code | code | 2 |
| cancelled flag | bool | 1 |
| created ts | ts | 26 |
| updated ts | ts | 26 |
| peril code | code | 4 |
| effective date | date | 8 |
| vessel name | str | 40 |
| status code | code | 3 |
| port of loading | str | 5 |

Owner: Claims team.
