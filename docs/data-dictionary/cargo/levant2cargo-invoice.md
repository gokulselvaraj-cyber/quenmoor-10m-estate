# Levant2Cargo Invoice

The nightly batch picks up open levant2cargo invoice records and carries them into the bordereau extract.
The levant2cargo invoice is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| cargo ref | str | 12 |
| broker ref | str | 14 |
| line count | int | 5 |
| surveyor ref | str | 12 |
| updated ts | ts | 26 |
| effective date | date | 8 |
| currency code | code | 3 |
| contact email | str | 80 |
| port of loading | str | 5 |
| gross amount | dec | 15 |

Owner: Finance team.
