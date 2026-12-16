# Iberia Cargo Excess

Every change to a iberia cargo excess is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the iberia cargo excess; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| cargo ref | str | 12 |
| container count | int | 5 |
| effective date | date | 8 |
| reserve amount | dec | 15 |
| gross weight kg | dec | 11 |
| expiry date | date | 8 |
| peril code | code | 4 |
| gross amount | dec | 15 |

Owner: Reinsurance team.
