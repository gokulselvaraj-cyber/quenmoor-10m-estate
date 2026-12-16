# Emea Broker Retrocession

Underwriting authority limits apply to the emea broker retrocession; amounts above the limit go to a referral queue.
Every change to a emea broker retrocession is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| broker ref | str | 12 |
| deductible amount | dec | 15 |
| country code | code | 2 |
| rate pct | dec | 7 |
| container count | int | 5 |
| expiry date | date | 8 |
| port of discharge | str | 5 |
| updated ts | ts | 26 |
| net amount | dec | 15 |
| quantity | int | 9 |
| line count | int | 5 |
| sum insured | dec | 15 |
| contact email | str | 80 |

Owner: Reinsurance team.
