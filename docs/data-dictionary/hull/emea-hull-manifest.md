# Emea Hull Manifest

Every change to a emea hull manifest is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the emea hull manifest; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| hull ref | str | 12 |
| line count | int | 5 |
| currency code | code | 3 |
| tax amount | dec | 13 |
| net amount | dec | 15 |
| created ts | ts | 26 |
| rate pct | dec | 7 |
| peril code | code | 4 |
| remarks | str | 120 |
| insured name | str | 60 |
| approved flag | bool | 1 |
| port of discharge | str | 5 |
| gross amount | dec | 15 |

Owner: Finance team.
