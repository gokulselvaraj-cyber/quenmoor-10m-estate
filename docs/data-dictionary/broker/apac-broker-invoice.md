# Apac Broker Invoice

The apac broker invoice is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open apac broker invoice records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| broker ref | str | 16 |
| contact email | str | 80 |
| reserve amount | dec | 15 |
| deductible amount | dec | 15 |
| created ts | ts | 26 |
| sum insured | dec | 15 |
| line count | int | 5 |
| updated ts | ts | 26 |
| settlement date | date | 8 |
| lien flag | bool | 1 |
| port of loading | str | 5 |
| cargo class | code | 4 |
| remarks | str | 120 |

Owner: Operations team.
