# Iberia1Inland Clause

The nightly batch picks up open iberia1inland clause records and carries them into the bordereau extract.
The iberia1inland clause is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| inland ref | str | 10 |
| broker ref | str | 14 |
| contact email | str | 80 |
| lien flag | bool | 1 |
| country code | code | 2 |
| deductible amount | dec | 15 |
| approved flag | bool | 1 |
| port of discharge | str | 5 |
| sum insured | dec | 15 |
| vessel name | str | 40 |
| settlement date | date | 8 |
| port of loading | str | 5 |
| container count | int | 5 |

Owner: Claims team.
