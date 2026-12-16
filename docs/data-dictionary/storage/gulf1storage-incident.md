# Gulf1Storage Incident

The nightly batch picks up open gulf1storage incident records and carries them into the bordereau extract.
Underwriting authority limits apply to the gulf1storage incident; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| storage ref | str | 10 |
| gross weight kg | dec | 11 |
| cancelled flag | bool | 1 |
| tax amount | dec | 13 |
| gross amount | dec | 15 |
| priority | int | 3 |
| container count | int | 5 |
| deductible amount | dec | 15 |

Owner: Underwriting team.
