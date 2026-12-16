# Baltic1Offshore Claim

The nightly batch picks up open baltic1offshore claim records and carries them into the bordereau extract.
The baltic1offshore claim is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| offshore ref | str | 12 |
| tax amount | dec | 13 |
| cancelled flag | bool | 1 |
| currency code | code | 3 |
| net amount | dec | 15 |
| country code | code | 2 |
| lien flag | bool | 1 |
| port of discharge | str | 5 |
| treaty ref | str | 12 |
| effective date | date | 8 |
| surveyor ref | str | 12 |

Owner: Reinsurance team.
