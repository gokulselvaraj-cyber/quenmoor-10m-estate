# Baltic Project Statement

The nightly batch picks up open baltic project statement records and carries them into the bordereau extract.
The baltic project statement is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| project ref | str | 16 |
| sum insured | dec | 15 |
| port of loading | str | 5 |
| contact email | str | 80 |
| surveyor ref | str | 12 |
| net amount | dec | 15 |
| lien flag | bool | 1 |
| expiry date | date | 8 |

Owner: Finance team.
