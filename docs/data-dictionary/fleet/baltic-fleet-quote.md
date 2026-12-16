# Baltic Fleet Quote

Underwriting authority limits apply to the baltic fleet quote; amounts above the limit go to a referral queue.
Every change to a baltic fleet quote is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| fleet ref | str | 12 |
| line count | int | 5 |
| port of discharge | str | 5 |
| expiry date | date | 8 |
| peril code | code | 4 |
| updated ts | ts | 26 |
| net amount | dec | 15 |
| gross amount | dec | 15 |
| treaty ref | str | 12 |
| contact email | str | 80 |

Owner: Operations team.
