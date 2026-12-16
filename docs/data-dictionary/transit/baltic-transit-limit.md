# Baltic Transit Limit

Every change to a baltic transit limit is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the baltic transit limit; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| transit ref | str | 16 |
| status code | code | 3 |
| country code | code | 2 |
| updated ts | ts | 26 |
| created by | str | 12 |
| cargo class | code | 4 |
| rate pct | dec | 7 |
| currency code | code | 3 |
| contact email | str | 80 |

Owner: Reinsurance team.
