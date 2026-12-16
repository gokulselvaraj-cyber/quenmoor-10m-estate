# Baltic Hull Certificate

Underwriting authority limits apply to the baltic hull certificate; amounts above the limit go to a referral queue.
Finance reconciles the baltic hull certificate totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| hull ref | str | 10 |
| line count | int | 5 |
| container count | int | 5 |
| surveyor ref | str | 12 |
| gross amount | dec | 15 |
| tax amount | dec | 13 |
| contact email | str | 80 |
| net amount | dec | 15 |
| reserve amount | dec | 15 |
| priority | int | 3 |
| effective date | date | 8 |

Owner: Operations team.
