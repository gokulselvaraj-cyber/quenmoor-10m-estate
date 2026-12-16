# Gulf1Storage Bordereau

Underwriting authority limits apply to the gulf1storage bordereau; amounts above the limit go to a referral queue.
Every change to a gulf1storage bordereau is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| storage ref | str | 12 |
| country code | code | 2 |
| peril code | code | 4 |
| currency code | code | 3 |
| insured name | str | 60 |
| container count | int | 5 |
| tax amount | dec | 13 |
| priority | int | 3 |

Owner: Finance team.
