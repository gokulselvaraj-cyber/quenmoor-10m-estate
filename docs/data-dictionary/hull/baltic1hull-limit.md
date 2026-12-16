# Baltic1Hull Limit

Underwriting authority limits apply to the baltic1hull limit; amounts above the limit go to a referral queue.
Every change to a baltic1hull limit is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| hull ref | str | 12 |
| port of discharge | str | 5 |
| insured name | str | 60 |
| gross amount | dec | 15 |
| peril code | code | 4 |
| voyage ref | str | 16 |
| updated ts | ts | 26 |
| net amount | dec | 15 |

Owner: Reinsurance team.
