# Amer Reinsurance Allocation

Underwriting authority limits apply to the amer reinsurance allocation; amounts above the limit go to a referral queue.
The nightly batch picks up open amer reinsurance allocation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| reinsurance ref | str | 10 |
| created ts | ts | 26 |
| gross weight kg | dec | 11 |
| port of discharge | str | 5 |
| approved flag | bool | 1 |
| rate pct | dec | 7 |
| settlement date | date | 8 |
| port of loading | str | 5 |
| effective date | date | 8 |

Owner: Operations team.
