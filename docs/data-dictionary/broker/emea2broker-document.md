# Emea2Broker Document

Underwriting authority limits apply to the emea2broker document; amounts above the limit go to a referral queue.
Every change to a emea2broker document is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| broker ref | str | 12 |
| updated ts | ts | 26 |
| tax amount | dec | 13 |
| sum insured | dec | 15 |
| rate pct | dec | 7 |
| expiry date | date | 8 |
| settlement date | date | 8 |
| quantity | int | 9 |
| insured name | str | 60 |
| effective date | date | 8 |
| country code | code | 2 |
| line count | int | 5 |
| surveyor ref | str | 12 |

Owner: Operations team.
