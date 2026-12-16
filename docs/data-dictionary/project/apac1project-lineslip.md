# Apac1Project Lineslip

Underwriting authority limits apply to the apac1project lineslip; amounts above the limit go to a referral queue.
Every change to a apac1project lineslip is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| project ref | str | 10 |
| expiry date | date | 8 |
| created by | str | 12 |
| insured name | str | 60 |
| sum insured | dec | 15 |
| created ts | ts | 26 |
| priority | int | 3 |
| tax amount | dec | 13 |
| vessel name | str | 40 |
| rate pct | dec | 7 |

Owner: Reinsurance team.
