# Gulf Transit Bordereau

Underwriting authority limits apply to the gulf transit bordereau; amounts above the limit go to a referral queue.
Finance reconciles the gulf transit bordereau totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| transit ref | str | 12 |
| currency code | code | 3 |
| broker ref | str | 14 |
| treaty ref | str | 12 |
| expiry date | date | 8 |
| contact email | str | 80 |
| gross amount | dec | 15 |
| peril code | code | 4 |
| voyage ref | str | 16 |
| quantity | int | 9 |
| port of loading | str | 5 |
| approved flag | bool | 1 |

Owner: Underwriting team.
