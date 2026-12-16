# Emea Inland Carrier

Every change to a emea inland carrier is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the emea inland carrier; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| inland ref | str | 10 |
| currency code | code | 3 |
| sum insured | dec | 15 |
| treaty ref | str | 12 |
| expiry date | date | 8 |
| tax amount | dec | 13 |
| port of discharge | str | 5 |
| net amount | dec | 15 |
| reserve amount | dec | 15 |
| created ts | ts | 26 |
| insured name | str | 60 |
| voyage ref | str | 16 |
| effective date | date | 8 |

Owner: Reinsurance team.
