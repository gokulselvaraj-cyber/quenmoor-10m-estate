# Iberia1Hull Voyage

The iberia1hull voyage is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the iberia1hull voyage; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| hull ref | str | 12 |
| effective date | date | 8 |
| vessel name | str | 40 |
| sum insured | dec | 15 |
| created by | str | 12 |
| port of discharge | str | 5 |
| expiry date | date | 8 |
| contact email | str | 80 |
| insured name | str | 60 |
| gross amount | dec | 15 |
| quantity | int | 9 |
| broker ref | str | 14 |
| container count | int | 5 |

Owner: Operations team.
