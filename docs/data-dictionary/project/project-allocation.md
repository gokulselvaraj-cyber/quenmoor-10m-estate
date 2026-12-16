# Project Allocation

The nightly batch picks up open project allocation records and carries them into the bordereau extract.
Every change to a project allocation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| project ref | str | 10 |
| updated ts | ts | 26 |
| lien flag | bool | 1 |
| deductible amount | dec | 15 |
| broker ref | str | 14 |
| expiry date | date | 8 |
| insured name | str | 60 |
| contact email | str | 80 |
| line count | int | 5 |
| cancelled flag | bool | 1 |
| port of discharge | str | 5 |
| reserve amount | dec | 15 |

Owner: Underwriting team.
