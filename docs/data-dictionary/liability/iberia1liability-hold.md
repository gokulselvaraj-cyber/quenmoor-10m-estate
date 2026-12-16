# Iberia1Liability Hold

The nightly batch picks up open iberia1liability hold records and carries them into the bordereau extract.
The nightly batch picks up open iberia1liability hold records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| liability ref | str | 10 |
| expiry date | date | 8 |
| lien flag | bool | 1 |
| line count | int | 5 |
| tax amount | dec | 13 |
| effective date | date | 8 |
| port of discharge | str | 5 |
| peril code | code | 4 |
| priority | int | 3 |
| broker ref | str | 14 |

Owner: Underwriting team.
