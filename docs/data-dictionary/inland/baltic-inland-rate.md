# Baltic Inland Rate

The nightly batch picks up open baltic inland rate records and carries them into the bordereau extract.
Underwriting authority limits apply to the baltic inland rate; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| inland ref | str | 16 |
| status code | code | 3 |
| created by | str | 12 |
| broker ref | str | 14 |
| contact email | str | 80 |
| gross weight kg | dec | 11 |
| approved flag | bool | 1 |
| country code | code | 2 |
| voyage ref | str | 16 |
| currency code | code | 3 |
| created ts | ts | 26 |
| effective date | date | 8 |

Owner: Claims team.
