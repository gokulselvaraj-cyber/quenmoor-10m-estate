# Gulf1Fleet Endorsement

Underwriting authority limits apply to the gulf1fleet endorsement; amounts above the limit go to a referral queue.
The nightly batch picks up open gulf1fleet endorsement records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| fleet ref | str | 12 |
| deductible amount | dec | 15 |
| lien flag | bool | 1 |
| currency code | code | 3 |
| surveyor ref | str | 12 |
| container count | int | 5 |
| rate pct | dec | 7 |
| broker ref | str | 14 |
| tax amount | dec | 13 |
| insured name | str | 60 |

Owner: Underwriting team.
