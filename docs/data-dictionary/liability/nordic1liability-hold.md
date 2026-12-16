# Nordic1Liability Hold

The nordic1liability hold is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open nordic1liability hold records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| liability ref | str | 16 |
| rate pct | dec | 7 |
| broker ref | str | 14 |
| reserve amount | dec | 15 |
| port of discharge | str | 5 |
| effective date | date | 8 |
| gross amount | dec | 15 |
| tax amount | dec | 13 |

Owner: Underwriting team.
