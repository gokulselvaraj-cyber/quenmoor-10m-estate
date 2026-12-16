# Emea1Broker Insured

Underwriting authority limits apply to the emea1broker insured; amounts above the limit go to a referral queue.
Finance reconciles the emea1broker insured totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| broker ref | str | 10 |
| vessel name | str | 40 |
| cancelled flag | bool | 1 |
| priority | int | 3 |
| voyage ref | str | 16 |
| status code | code | 3 |
| created ts | ts | 26 |
| expiry date | date | 8 |
| created by | str | 12 |
| port of discharge | str | 5 |
| sum insured | dec | 15 |
| contact email | str | 80 |
| updated ts | ts | 26 |

Owner: Operations team.
