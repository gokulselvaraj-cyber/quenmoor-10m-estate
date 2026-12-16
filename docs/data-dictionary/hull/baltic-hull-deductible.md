# Baltic Hull Deductible

Every change to a baltic hull deductible is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the baltic hull deductible; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| hull ref | str | 16 |
| vessel name | str | 40 |
| net amount | dec | 15 |
| rate pct | dec | 7 |
| port of discharge | str | 5 |
| lien flag | bool | 1 |
| tax amount | dec | 13 |
| sum insured | dec | 15 |
| gross amount | dec | 15 |
| currency code | code | 3 |
| surveyor ref | str | 12 |
| insured name | str | 60 |
| peril code | code | 4 |

Owner: Reinsurance team.
