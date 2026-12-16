# Gulf Fleet Premium

Every change to a gulf fleet premium is written to the audit table with the user id and a timestamp.
Every change to a gulf fleet premium is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| fleet ref | str | 10 |
| lien flag | bool | 1 |
| peril code | code | 4 |
| deductible amount | dec | 15 |
| quantity | int | 9 |
| contact email | str | 80 |
| settlement date | date | 8 |
| insured name | str | 60 |
| expiry date | date | 8 |
| container count | int | 5 |

Owner: Reinsurance team.
