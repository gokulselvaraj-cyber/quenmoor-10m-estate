# Baltic Fleet Depot

The nightly batch picks up open baltic fleet depot records and carries them into the bordereau extract.
Underwriting authority limits apply to the baltic fleet depot; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| fleet ref | str | 10 |
| created by | str | 12 |
| cargo class | code | 4 |
| currency code | code | 3 |
| updated ts | ts | 26 |
| gross weight kg | dec | 11 |
| contact email | str | 80 |
| insured name | str | 60 |
| line count | int | 5 |
| reserve amount | dec | 15 |
| status code | code | 3 |
| surveyor ref | str | 12 |
| net amount | dec | 15 |

Owner: Operations team.
