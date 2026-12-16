# Baltic Cargo Slip

Underwriting authority limits apply to the baltic cargo slip; amounts above the limit go to a referral queue.
The nightly batch picks up open baltic cargo slip records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| cargo ref | str | 16 |
| priority | int | 3 |
| created ts | ts | 26 |
| effective date | date | 8 |
| settlement date | date | 8 |
| tax amount | dec | 13 |
| approved flag | bool | 1 |
| sum insured | dec | 15 |
| status code | code | 3 |
| quantity | int | 9 |

Owner: Operations team.
