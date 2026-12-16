# Emea1Transit Quote

Underwriting authority limits apply to the emea1transit quote; amounts above the limit go to a referral queue.
Every change to a emea1transit quote is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| transit ref | str | 16 |
| country code | code | 2 |
| peril code | code | 4 |
| surveyor ref | str | 12 |
| gross weight kg | dec | 11 |
| remarks | str | 120 |
| contact email | str | 80 |
| voyage ref | str | 16 |
| effective date | date | 8 |
| rate pct | dec | 7 |
| port of loading | str | 5 |
| created ts | ts | 26 |
| cancelled flag | bool | 1 |

Owner: Finance team.
