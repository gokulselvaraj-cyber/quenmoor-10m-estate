# Levant2Fleet Claim

The nightly batch picks up open levant2fleet claim records and carries them into the bordereau extract.
The levant2fleet claim is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| fleet ref | str | 12 |
| insured name | str | 60 |
| lien flag | bool | 1 |
| container count | int | 5 |
| voyage ref | str | 16 |
| created ts | ts | 26 |
| line count | int | 5 |
| remarks | str | 120 |
| deductible amount | dec | 15 |
| cargo class | code | 4 |
| status code | code | 3 |
| rate pct | dec | 7 |

Owner: Reinsurance team.
