# Nordic1Marine Voyage

Every change to a nordic1marine voyage is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the nordic1marine voyage; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| marine ref | str | 16 |
| currency code | code | 3 |
| peril code | code | 4 |
| line count | int | 5 |
| remarks | str | 120 |
| voyage ref | str | 16 |
| container count | int | 5 |
| broker ref | str | 14 |
| treaty ref | str | 12 |
| rate pct | dec | 7 |
| effective date | date | 8 |
| sum insured | dec | 15 |
| cancelled flag | bool | 1 |

Owner: Operations team.
