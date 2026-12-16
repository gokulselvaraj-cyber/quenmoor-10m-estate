# Iberia1Liability Limit

Every change to a iberia1liability limit is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the iberia1liability limit; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| liability ref | str | 16 |
| sum insured | dec | 15 |
| priority | int | 3 |
| reserve amount | dec | 15 |
| country code | code | 2 |
| status code | code | 3 |
| net amount | dec | 15 |
| updated ts | ts | 26 |
| insured name | str | 60 |
| rate pct | dec | 7 |
| expiry date | date | 8 |
| port of loading | str | 5 |
| created by | str | 12 |

Owner: Claims team.
