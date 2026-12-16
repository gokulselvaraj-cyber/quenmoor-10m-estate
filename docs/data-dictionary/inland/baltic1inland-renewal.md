# Baltic1Inland Renewal

Underwriting authority limits apply to the baltic1inland renewal; amounts above the limit go to a referral queue.
Every change to a baltic1inland renewal is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| inland ref | str | 12 |
| port of discharge | str | 5 |
| approved flag | bool | 1 |
| country code | code | 2 |
| sum insured | dec | 15 |
| status code | code | 3 |
| container count | int | 5 |
| settlement date | date | 8 |
| cancelled flag | bool | 1 |
| gross amount | dec | 15 |
| voyage ref | str | 16 |
| port of loading | str | 5 |

Owner: Finance team.
