# Baltic1Marine Inspection

Underwriting authority limits apply to the baltic1marine inspection; amounts above the limit go to a referral queue.
The nightly batch picks up open baltic1marine inspection records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| marine ref | str | 12 |
| treaty ref | str | 12 |
| gross weight kg | dec | 11 |
| line count | int | 5 |
| lien flag | bool | 1 |
| insured name | str | 60 |
| surveyor ref | str | 12 |
| created ts | ts | 26 |
| updated ts | ts | 26 |
| tax amount | dec | 13 |
| peril code | code | 4 |
| container count | int | 5 |
| cancelled flag | bool | 1 |

Owner: Underwriting team.
