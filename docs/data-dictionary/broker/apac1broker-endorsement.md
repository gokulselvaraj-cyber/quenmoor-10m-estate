# Apac1Broker Endorsement

Every change to a apac1broker endorsement is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the apac1broker endorsement; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| broker ref | str | 10 |
| sum insured | dec | 15 |
| treaty ref | str | 12 |
| insured name | str | 60 |
| peril code | code | 4 |
| contact email | str | 80 |
| reserve amount | dec | 15 |
| rate pct | dec | 7 |

Owner: Claims team.
