# Gulf Broker Exclusion

Every change to a gulf broker exclusion is written to the audit table with the user id and a timestamp.
Every change to a gulf broker exclusion is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| broker ref | str | 10 |
| peril code | code | 4 |
| expiry date | date | 8 |
| insured name | str | 60 |
| net amount | dec | 15 |
| container count | int | 5 |
| sum insured | dec | 15 |
| created ts | ts | 26 |
| quantity | int | 9 |
| reserve amount | dec | 15 |
| gross amount | dec | 15 |
| line count | int | 5 |

Owner: Operations team.
