# Apac1Transit Port

Every change to a apac1transit port is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the apac1transit port; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| transit ref | str | 12 |
| sum insured | dec | 15 |
| country code | code | 2 |
| line count | int | 5 |
| rate pct | dec | 7 |
| tax amount | dec | 13 |
| expiry date | date | 8 |
| updated ts | ts | 26 |
| peril code | code | 4 |
| vessel name | str | 40 |

Owner: Claims team.
