# Baltic Reinsurance Peril

The nightly batch picks up open baltic reinsurance peril records and carries them into the bordereau extract.
Underwriting authority limits apply to the baltic reinsurance peril; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| reinsurance ref | str | 12 |
| cargo class | code | 4 |
| currency code | code | 3 |
| contact email | str | 80 |
| settlement date | date | 8 |
| expiry date | date | 8 |
| gross weight kg | dec | 11 |
| effective date | date | 8 |
| country code | code | 2 |
| approved flag | bool | 1 |
| sum insured | dec | 15 |
| created by | str | 12 |

Owner: Underwriting team.
