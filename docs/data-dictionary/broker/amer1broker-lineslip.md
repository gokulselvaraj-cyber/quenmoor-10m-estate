# Amer1Broker Lineslip

Underwriting authority limits apply to the amer1broker lineslip; amounts above the limit go to a referral queue.
Finance reconciles the amer1broker lineslip totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| broker ref | str | 10 |
| container count | int | 5 |
| peril code | code | 4 |
| deductible amount | dec | 15 |
| reserve amount | dec | 15 |
| updated ts | ts | 26 |
| insured name | str | 60 |
| port of discharge | str | 5 |
| priority | int | 3 |
| created by | str | 12 |
| sum insured | dec | 15 |
| gross weight kg | dec | 11 |
| contact email | str | 80 |

Owner: Reinsurance team.
