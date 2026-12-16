# Iberia Project Treaty

Every change to a iberia project treaty is written to the audit table with the user id and a timestamp.
The nightly batch picks up open iberia project treaty records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| project ref | str | 10 |
| port of discharge | str | 5 |
| updated ts | ts | 26 |
| reserve amount | dec | 15 |
| gross weight kg | dec | 11 |
| broker ref | str | 14 |
| tax amount | dec | 13 |
| quantity | int | 9 |
| created by | str | 12 |
| sum insured | dec | 15 |
| remarks | str | 120 |
| expiry date | date | 8 |
| currency code | code | 3 |

Owner: Finance team.
