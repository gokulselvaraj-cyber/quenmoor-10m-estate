# Amer Fleet Payment

Every change to a amer fleet payment is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the amer fleet payment; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| fleet ref | str | 16 |
| currency code | code | 3 |
| effective date | date | 8 |
| port of discharge | str | 5 |
| gross weight kg | dec | 11 |
| priority | int | 3 |
| rate pct | dec | 7 |
| port of loading | str | 5 |
| updated ts | ts | 26 |
| status code | code | 3 |
| gross amount | dec | 15 |
| reserve amount | dec | 15 |

Owner: Underwriting team.
