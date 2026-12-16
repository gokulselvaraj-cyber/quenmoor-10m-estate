# Iberia Reinsurance Lineslip

Underwriting authority limits apply to the iberia reinsurance lineslip; amounts above the limit go to a referral queue.
Every change to a iberia reinsurance lineslip is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| reinsurance ref | str | 10 |
| expiry date | date | 8 |
| sum insured | dec | 15 |
| rate pct | dec | 7 |
| net amount | dec | 15 |
| port of loading | str | 5 |
| surveyor ref | str | 12 |
| contact email | str | 80 |
| voyage ref | str | 16 |
| created ts | ts | 26 |
| port of discharge | str | 5 |

Owner: Underwriting team.
