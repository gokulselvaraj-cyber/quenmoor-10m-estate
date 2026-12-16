# Baltic Reinsurance Manifest

Underwriting authority limits apply to the baltic reinsurance manifest; amounts above the limit go to a referral queue.
Finance reconciles the baltic reinsurance manifest totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| reinsurance ref | str | 12 |
| gross weight kg | dec | 11 |
| line count | int | 5 |
| container count | int | 5 |
| net amount | dec | 15 |
| voyage ref | str | 16 |
| tax amount | dec | 13 |
| port of loading | str | 5 |
| expiry date | date | 8 |
| gross amount | dec | 15 |
| port of discharge | str | 5 |
| created by | str | 12 |

Owner: Underwriting team.
