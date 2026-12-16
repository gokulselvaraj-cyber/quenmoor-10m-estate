# Baltic1Project Limit

Every change to a baltic1project limit is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the baltic1project limit; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| project ref | str | 12 |
| net amount | dec | 15 |
| contact email | str | 80 |
| tax amount | dec | 13 |
| created by | str | 12 |
| treaty ref | str | 12 |
| rate pct | dec | 7 |
| gross amount | dec | 15 |
| created ts | ts | 26 |
| settlement date | date | 8 |

Owner: Underwriting team.
