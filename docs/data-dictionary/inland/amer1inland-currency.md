# Amer1Inland Currency

Every change to a amer1inland currency is written to the audit table with the user id and a timestamp.
The nightly batch picks up open amer1inland currency records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| inland ref | str | 10 |
| broker ref | str | 14 |
| currency code | code | 3 |
| contact email | str | 80 |
| net amount | dec | 15 |
| lien flag | bool | 1 |
| settlement date | date | 8 |
| port of discharge | str | 5 |
| container count | int | 5 |

Owner: Underwriting team.
