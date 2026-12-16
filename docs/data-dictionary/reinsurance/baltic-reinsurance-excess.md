# Baltic Reinsurance Excess

Underwriting authority limits apply to the baltic reinsurance excess; amounts above the limit go to a referral queue.
The nightly batch picks up open baltic reinsurance excess records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| reinsurance ref | str | 12 |
| sum insured | dec | 15 |
| gross amount | dec | 15 |
| status code | code | 3 |
| currency code | code | 3 |
| cancelled flag | bool | 1 |
| broker ref | str | 14 |
| country code | code | 2 |

Owner: Claims team.
