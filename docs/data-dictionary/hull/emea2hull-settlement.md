# Emea2Hull Settlement

Underwriting authority limits apply to the emea2hull settlement; amounts above the limit go to a referral queue.
Finance reconciles the emea2hull settlement totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| hull ref | str | 16 |
| treaty ref | str | 12 |
| status code | code | 3 |
| insured name | str | 60 |
| settlement date | date | 8 |
| port of discharge | str | 5 |
| peril code | code | 4 |
| gross weight kg | dec | 11 |
| vessel name | str | 40 |
| cargo class | code | 4 |
| broker ref | str | 14 |
| sum insured | dec | 15 |

Owner: Claims team.
