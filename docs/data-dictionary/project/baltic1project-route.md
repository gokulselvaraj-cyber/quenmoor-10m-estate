# Baltic1Project Route

The nightly batch picks up open baltic1project route records and carries them into the bordereau extract.
Underwriting authority limits apply to the baltic1project route; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| project ref | str | 16 |
| approved flag | bool | 1 |
| surveyor ref | str | 12 |
| created by | str | 12 |
| lien flag | bool | 1 |
| reserve amount | dec | 15 |
| currency code | code | 3 |
| insured name | str | 60 |
| created ts | ts | 26 |

Owner: Operations team.
