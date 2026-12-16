# Offshore Bordereau

The offshore bordereau is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open offshore bordereau records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| offshore ref | str | 12 |
| effective date | date | 8 |
| gross amount | dec | 15 |
| lien flag | bool | 1 |
| deductible amount | dec | 15 |
| vessel name | str | 40 |
| reserve amount | dec | 15 |
| insured name | str | 60 |

Owner: Finance team.
