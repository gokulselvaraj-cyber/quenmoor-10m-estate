# Baltic1Cargo Rate

The nightly batch picks up open baltic1cargo rate records and carries them into the bordereau extract.
Underwriting authority limits apply to the baltic1cargo rate; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| cargo ref | str | 12 |
| contact email | str | 80 |
| reserve amount | dec | 15 |
| priority | int | 3 |
| peril code | code | 4 |
| insured name | str | 60 |
| quantity | int | 9 |
| voyage ref | str | 16 |
| line count | int | 5 |

Owner: Underwriting team.
