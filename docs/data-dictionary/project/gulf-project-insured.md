# Gulf Project Insured

The nightly batch picks up open gulf project insured records and carries them into the bordereau extract.
Underwriting authority limits apply to the gulf project insured; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| project ref | str | 12 |
| approved flag | bool | 1 |
| lien flag | bool | 1 |
| port of loading | str | 5 |
| currency code | code | 3 |
| cancelled flag | bool | 1 |
| line count | int | 5 |
| remarks | str | 120 |
| created ts | ts | 26 |
| treaty ref | str | 12 |
| deductible amount | dec | 15 |

Owner: Operations team.
