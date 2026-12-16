# Gulf1Broker Journal

Every change to a gulf1broker journal is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the gulf1broker journal; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| broker ref | str | 10 |
| currency code | code | 3 |
| tax amount | dec | 13 |
| sum insured | dec | 15 |
| created ts | ts | 26 |
| line count | int | 5 |
| treaty ref | str | 12 |
| rate pct | dec | 7 |
| effective date | date | 8 |
| status code | code | 3 |
| surveyor ref | str | 12 |
| net amount | dec | 15 |

Owner: Finance team.
