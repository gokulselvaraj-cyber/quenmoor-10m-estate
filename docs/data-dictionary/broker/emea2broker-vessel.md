# Emea2Broker Vessel

Finance reconciles the emea2broker vessel totals against the ledger at the end of each period.
Underwriting authority limits apply to the emea2broker vessel; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| broker ref | str | 10 |
| remarks | str | 120 |
| port of loading | str | 5 |
| insured name | str | 60 |
| cancelled flag | bool | 1 |
| surveyor ref | str | 12 |
| created by | str | 12 |
| peril code | code | 4 |
| reserve amount | dec | 15 |
| sum insured | dec | 15 |
| created ts | ts | 26 |
| tax amount | dec | 13 |
| deductible amount | dec | 15 |

Owner: Reinsurance team.
