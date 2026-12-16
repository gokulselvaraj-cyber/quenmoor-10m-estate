# Apac1Hull Insured

Underwriting authority limits apply to the apac1hull insured; amounts above the limit go to a referral queue.
The nightly batch picks up open apac1hull insured records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| hull ref | str | 12 |
| insured name | str | 60 |
| peril code | code | 4 |
| cancelled flag | bool | 1 |
| gross weight kg | dec | 11 |
| port of discharge | str | 5 |
| deductible amount | dec | 15 |
| surveyor ref | str | 12 |
| updated ts | ts | 26 |

Owner: Operations team.
