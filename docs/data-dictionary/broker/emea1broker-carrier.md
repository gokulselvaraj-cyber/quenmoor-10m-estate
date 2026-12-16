# Emea1Broker Carrier

Underwriting authority limits apply to the emea1broker carrier; amounts above the limit go to a referral queue.
Every change to a emea1broker carrier is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| broker ref | str | 16 |
| updated ts | ts | 26 |
| currency code | code | 3 |
| remarks | str | 120 |
| rate pct | dec | 7 |
| gross weight kg | dec | 11 |
| line count | int | 5 |
| expiry date | date | 8 |
| gross amount | dec | 15 |
| vessel name | str | 40 |
| country code | code | 2 |
| contact email | str | 80 |

Owner: Operations team.
