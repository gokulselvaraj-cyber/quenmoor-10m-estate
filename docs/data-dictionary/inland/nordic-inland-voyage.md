# Nordic Inland Voyage

Underwriting authority limits apply to the nordic inland voyage; amounts above the limit go to a referral queue.
The nightly batch picks up open nordic inland voyage records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| inland ref | str | 12 |
| deductible amount | dec | 15 |
| broker ref | str | 14 |
| gross weight kg | dec | 11 |
| rate pct | dec | 7 |
| remarks | str | 120 |
| port of discharge | str | 5 |
| effective date | date | 8 |

Owner: Claims team.
