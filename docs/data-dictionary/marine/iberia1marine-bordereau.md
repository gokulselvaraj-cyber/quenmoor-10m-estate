# Iberia1Marine Bordereau

Underwriting authority limits apply to the iberia1marine bordereau; amounts above the limit go to a referral queue.
The nightly batch picks up open iberia1marine bordereau records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| marine ref | str | 10 |
| approved flag | bool | 1 |
| cancelled flag | bool | 1 |
| port of discharge | str | 5 |
| treaty ref | str | 12 |
| lien flag | bool | 1 |
| deductible amount | dec | 15 |
| expiry date | date | 8 |
| gross amount | dec | 15 |
| surveyor ref | str | 12 |
| insured name | str | 60 |
| updated ts | ts | 26 |

Owner: Finance team.
