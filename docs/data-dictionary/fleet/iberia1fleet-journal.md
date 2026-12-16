# Iberia1Fleet Journal

Underwriting authority limits apply to the iberia1fleet journal; amounts above the limit go to a referral queue.
Every change to a iberia1fleet journal is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| fleet ref | str | 12 |
| country code | code | 2 |
| port of discharge | str | 5 |
| updated ts | ts | 26 |
| effective date | date | 8 |
| remarks | str | 120 |
| gross amount | dec | 15 |
| reserve amount | dec | 15 |
| surveyor ref | str | 12 |
| quantity | int | 9 |
| container count | int | 5 |
| vessel name | str | 40 |
| rate pct | dec | 7 |

Owner: Operations team.
