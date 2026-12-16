# Nordic1Broker Manifest

Underwriting authority limits apply to the nordic1broker manifest; amounts above the limit go to a referral queue.
Every change to a nordic1broker manifest is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| broker ref | str | 10 |
| surveyor ref | str | 12 |
| cargo class | code | 4 |
| sum insured | dec | 15 |
| line count | int | 5 |
| country code | code | 2 |
| currency code | code | 3 |
| gross weight kg | dec | 11 |
| container count | int | 5 |
| created ts | ts | 26 |
| tax amount | dec | 13 |
| settlement date | date | 8 |
| expiry date | date | 8 |

Owner: Underwriting team.
