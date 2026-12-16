# Baltic Inland Adjuster

The nightly batch picks up open baltic inland adjuster records and carries them into the bordereau extract.
Underwriting authority limits apply to the baltic inland adjuster; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| inland ref | str | 16 |
| surveyor ref | str | 12 |
| container count | int | 5 |
| port of loading | str | 5 |
| port of discharge | str | 5 |
| lien flag | bool | 1 |
| status code | code | 3 |
| deductible amount | dec | 15 |
| country code | code | 2 |
| gross weight kg | dec | 11 |
| line count | int | 5 |
| approved flag | bool | 1 |
| insured name | str | 60 |

Owner: Claims team.
