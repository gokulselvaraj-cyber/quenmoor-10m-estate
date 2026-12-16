# Amer Fleet Quote

The nightly batch picks up open amer fleet quote records and carries them into the bordereau extract.
Every change to a amer fleet quote is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| fleet ref | str | 12 |
| reserve amount | dec | 15 |
| settlement date | date | 8 |
| quantity | int | 9 |
| updated ts | ts | 26 |
| port of loading | str | 5 |
| insured name | str | 60 |
| contact email | str | 80 |
| voyage ref | str | 16 |
| sum insured | dec | 15 |
| created by | str | 12 |
| status code | code | 3 |

Owner: Underwriting team.
