# Iberia1Project Hold

Every change to a iberia1project hold is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the iberia1project hold; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| project ref | str | 12 |
| net amount | dec | 15 |
| sum insured | dec | 15 |
| cancelled flag | bool | 1 |
| country code | code | 2 |
| effective date | date | 8 |
| rate pct | dec | 7 |
| gross weight kg | dec | 11 |
| treaty ref | str | 12 |
| status code | code | 3 |
| peril code | code | 4 |
| tax amount | dec | 13 |

Owner: Claims team.
