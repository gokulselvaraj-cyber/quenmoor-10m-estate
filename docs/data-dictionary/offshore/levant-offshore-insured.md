# Levant Offshore Insured

The nightly batch picks up open levant offshore insured records and carries them into the bordereau extract.
The levant offshore insured is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| offshore ref | str | 10 |
| lien flag | bool | 1 |
| remarks | str | 120 |
| port of discharge | str | 5 |
| cargo class | code | 4 |
| contact email | str | 80 |
| gross amount | dec | 15 |
| settlement date | date | 8 |

Owner: Underwriting team.
