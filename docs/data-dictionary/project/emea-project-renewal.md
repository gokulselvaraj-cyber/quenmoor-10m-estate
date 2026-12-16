# Emea Project Renewal

Underwriting authority limits apply to the emea project renewal; amounts above the limit go to a referral queue.
Every change to a emea project renewal is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| project ref | str | 10 |
| status code | code | 3 |
| priority | int | 3 |
| sum insured | dec | 15 |
| expiry date | date | 8 |
| container count | int | 5 |
| treaty ref | str | 12 |
| lien flag | bool | 1 |
| approved flag | bool | 1 |
| created ts | ts | 26 |
| deductible amount | dec | 15 |
| reserve amount | dec | 15 |

Owner: Claims team.
