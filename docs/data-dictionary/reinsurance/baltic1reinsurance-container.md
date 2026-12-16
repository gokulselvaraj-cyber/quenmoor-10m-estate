# Baltic1Reinsurance Container

The nightly batch picks up open baltic1reinsurance container records and carries them into the bordereau extract.
The baltic1reinsurance container is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| reinsurance ref | str | 16 |
| reserve amount | dec | 15 |
| lien flag | bool | 1 |
| quantity | int | 9 |
| port of discharge | str | 5 |
| insured name | str | 60 |
| expiry date | date | 8 |
| remarks | str | 120 |
| container count | int | 5 |

Owner: Operations team.
