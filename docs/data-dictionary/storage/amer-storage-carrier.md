# Amer Storage Carrier

Every change to a amer storage carrier is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the amer storage carrier; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| storage ref | str | 12 |
| remarks | str | 120 |
| sum insured | dec | 15 |
| net amount | dec | 15 |
| currency code | code | 3 |
| insured name | str | 60 |
| created ts | ts | 26 |
| vessel name | str | 40 |
| reserve amount | dec | 15 |
| lien flag | bool | 1 |
| port of loading | str | 5 |
| settlement date | date | 8 |
| status code | code | 3 |

Owner: Underwriting team.
