# Nordic Broker Exclusion

The nightly batch picks up open nordic broker exclusion records and carries them into the bordereau extract.
Underwriting authority limits apply to the nordic broker exclusion; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| broker ref | str | 10 |
| gross amount | dec | 15 |
| tax amount | dec | 13 |
| quantity | int | 9 |
| approved flag | bool | 1 |
| effective date | date | 8 |
| sum insured | dec | 15 |
| port of loading | str | 5 |
| cargo class | code | 4 |
| treaty ref | str | 12 |
| settlement date | date | 8 |
| container count | int | 5 |

Owner: Underwriting team.
