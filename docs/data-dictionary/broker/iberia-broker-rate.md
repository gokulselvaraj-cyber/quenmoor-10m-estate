# Iberia Broker Rate

Every change to a iberia broker rate is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the iberia broker rate; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| broker ref | str | 12 |
| deductible amount | dec | 15 |
| peril code | code | 4 |
| created ts | ts | 26 |
| country code | code | 2 |
| remarks | str | 120 |
| port of loading | str | 5 |
| port of discharge | str | 5 |
| insured name | str | 60 |
| created by | str | 12 |

Owner: Claims team.
