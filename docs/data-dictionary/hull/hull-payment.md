# Hull Payment

Every change to a hull payment is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the hull payment; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| hull ref | str | 16 |
| port of discharge | str | 5 |
| line count | int | 5 |
| lien flag | bool | 1 |
| vessel name | str | 40 |
| gross amount | dec | 15 |
| gross weight kg | dec | 11 |
| deductible amount | dec | 15 |
| rate pct | dec | 7 |
| port of loading | str | 5 |

Owner: Underwriting team.
