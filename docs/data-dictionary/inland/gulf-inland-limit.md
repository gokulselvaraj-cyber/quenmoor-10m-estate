# Gulf Inland Limit

Every change to a gulf inland limit is written to the audit table with the user id and a timestamp.
Every change to a gulf inland limit is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| inland ref | str | 16 |
| port of discharge | str | 5 |
| net amount | dec | 15 |
| status code | code | 3 |
| cargo class | code | 4 |
| broker ref | str | 14 |
| surveyor ref | str | 12 |
| peril code | code | 4 |
| lien flag | bool | 1 |
| currency code | code | 3 |
| reserve amount | dec | 15 |
| contact email | str | 80 |
| insured name | str | 60 |

Owner: Claims team.
