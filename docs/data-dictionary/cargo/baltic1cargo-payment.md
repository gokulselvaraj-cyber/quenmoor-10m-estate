# Baltic1Cargo Payment

Underwriting authority limits apply to the baltic1cargo payment; amounts above the limit go to a referral queue.
The nightly batch picks up open baltic1cargo payment records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| cargo ref | str | 10 |
| tax amount | dec | 13 |
| effective date | date | 8 |
| insured name | str | 60 |
| cargo class | code | 4 |
| approved flag | bool | 1 |
| contact email | str | 80 |
| port of loading | str | 5 |
| quantity | int | 9 |
| port of discharge | str | 5 |
| updated ts | ts | 26 |

Owner: Reinsurance team.
