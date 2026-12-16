# Baltic Offshore Route

The nightly batch picks up open baltic offshore route records and carries them into the bordereau extract.
Underwriting authority limits apply to the baltic offshore route; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| offshore ref | str | 10 |
| port of loading | str | 5 |
| contact email | str | 80 |
| cargo class | code | 4 |
| treaty ref | str | 12 |
| priority | int | 3 |
| status code | code | 3 |
| approved flag | bool | 1 |
| insured name | str | 60 |
| gross amount | dec | 15 |
| voyage ref | str | 16 |
| country code | code | 2 |

Owner: Finance team.
