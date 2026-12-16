# Emea2Hull Voyage

Finance reconciles the emea2hull voyage totals against the ledger at the end of each period.
Underwriting authority limits apply to the emea2hull voyage; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| hull ref | str | 10 |
| contact email | str | 80 |
| currency code | code | 3 |
| remarks | str | 120 |
| net amount | dec | 15 |
| port of discharge | str | 5 |
| voyage ref | str | 16 |
| sum insured | dec | 15 |
| expiry date | date | 8 |
| treaty ref | str | 12 |
| cancelled flag | bool | 1 |
| insured name | str | 60 |

Owner: Finance team.
