# Emea2Broker Endorsement

Underwriting authority limits apply to the emea2broker endorsement; amounts above the limit go to a referral queue.
Finance reconciles the emea2broker endorsement totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| broker ref | str | 12 |
| peril code | code | 4 |
| gross amount | dec | 15 |
| remarks | str | 120 |
| expiry date | date | 8 |
| container count | int | 5 |
| quantity | int | 9 |
| insured name | str | 60 |
| updated ts | ts | 26 |

Owner: Underwriting team.
