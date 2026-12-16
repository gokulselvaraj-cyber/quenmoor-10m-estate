# Nordic Cargo Invoice

The nightly batch picks up open nordic cargo invoice records and carries them into the bordereau extract.
Underwriting authority limits apply to the nordic cargo invoice; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| cargo ref | str | 10 |
| effective date | date | 8 |
| cargo class | code | 4 |
| updated ts | ts | 26 |
| treaty ref | str | 12 |
| gross weight kg | dec | 11 |
| contact email | str | 80 |
| gross amount | dec | 15 |
| line count | int | 5 |
| insured name | str | 60 |
| approved flag | bool | 1 |

Owner: Finance team.
