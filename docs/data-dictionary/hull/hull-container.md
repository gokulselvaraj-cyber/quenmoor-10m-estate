# Hull Container

The nightly batch picks up open hull container records and carries them into the bordereau extract.
The nightly batch picks up open hull container records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| hull ref | str | 12 |
| quantity | int | 9 |
| contact email | str | 80 |
| vessel name | str | 40 |
| gross weight kg | dec | 11 |
| treaty ref | str | 12 |
| broker ref | str | 14 |
| updated ts | ts | 26 |
| settlement date | date | 8 |
| port of loading | str | 5 |

Owner: Finance team.
