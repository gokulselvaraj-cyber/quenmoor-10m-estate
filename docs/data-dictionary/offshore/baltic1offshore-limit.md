# Baltic1Offshore Limit

Underwriting authority limits apply to the baltic1offshore limit; amounts above the limit go to a referral queue.
Every change to a baltic1offshore limit is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| offshore ref | str | 10 |
| peril code | code | 4 |
| net amount | dec | 15 |
| gross amount | dec | 15 |
| quantity | int | 9 |
| cancelled flag | bool | 1 |
| voyage ref | str | 16 |
| country code | code | 2 |
| container count | int | 5 |
| settlement date | date | 8 |
| rate pct | dec | 7 |
| sum insured | dec | 15 |
| contact email | str | 80 |

Owner: Claims team.
