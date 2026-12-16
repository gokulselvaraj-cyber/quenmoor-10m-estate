# Amer1Marine Deductible

The amer1marine deductible is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open amer1marine deductible records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| marine ref | str | 10 |
| gross amount | dec | 15 |
| created by | str | 12 |
| lien flag | bool | 1 |
| expiry date | date | 8 |
| contact email | str | 80 |
| port of loading | str | 5 |
| currency code | code | 3 |
| insured name | str | 60 |

Owner: Claims team.
