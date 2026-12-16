# Baltic1Marine Payment

Underwriting authority limits apply to the baltic1marine payment; amounts above the limit go to a referral queue.
The nightly batch picks up open baltic1marine payment records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| marine ref | str | 10 |
| line count | int | 5 |
| lien flag | bool | 1 |
| created by | str | 12 |
| approved flag | bool | 1 |
| insured name | str | 60 |
| remarks | str | 120 |
| status code | code | 3 |
| container count | int | 5 |
| port of discharge | str | 5 |
| deductible amount | dec | 15 |
| cancelled flag | bool | 1 |
| effective date | date | 8 |

Owner: Operations team.
