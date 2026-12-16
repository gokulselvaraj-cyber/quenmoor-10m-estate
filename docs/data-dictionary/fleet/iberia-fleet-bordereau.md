# Iberia Fleet Bordereau

Finance reconciles the iberia fleet bordereau totals against the ledger at the end of each period.
Underwriting authority limits apply to the iberia fleet bordereau; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| fleet ref | str | 12 |
| net amount | dec | 15 |
| quantity | int | 9 |
| gross weight kg | dec | 11 |
| surveyor ref | str | 12 |
| status code | code | 3 |
| tax amount | dec | 13 |
| treaty ref | str | 12 |
| peril code | code | 4 |
| gross amount | dec | 15 |

Owner: Underwriting team.
