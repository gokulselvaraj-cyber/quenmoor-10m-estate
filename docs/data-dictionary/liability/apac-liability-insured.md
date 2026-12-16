# Apac Liability Insured

Every change to a apac liability insured is written to the audit table with the user id and a timestamp.
The apac liability insured is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| liability ref | str | 12 |
| deductible amount | dec | 15 |
| updated ts | ts | 26 |
| lien flag | bool | 1 |
| gross amount | dec | 15 |
| tax amount | dec | 13 |
| approved flag | bool | 1 |
| remarks | str | 120 |

Owner: Finance team.
