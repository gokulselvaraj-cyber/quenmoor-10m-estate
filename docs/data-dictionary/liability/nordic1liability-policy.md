# Nordic1Liability Policy

The nightly batch picks up open nordic1liability policy records and carries them into the bordereau extract.
The nordic1liability policy is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| liability ref | str | 10 |
| deductible amount | dec | 15 |
| reserve amount | dec | 15 |
| gross amount | dec | 15 |
| vessel name | str | 40 |
| created by | str | 12 |
| port of loading | str | 5 |
| peril code | code | 4 |
| gross weight kg | dec | 11 |
| remarks | str | 120 |
| lien flag | bool | 1 |

Owner: Reinsurance team.
