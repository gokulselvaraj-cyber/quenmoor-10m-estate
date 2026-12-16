# Amer1Inland Treaty

Every change to a amer1inland treaty is written to the audit table with the user id and a timestamp.
The nightly batch picks up open amer1inland treaty records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| inland ref | str | 10 |
| rate pct | dec | 7 |
| gross amount | dec | 15 |
| contact email | str | 80 |
| cancelled flag | bool | 1 |
| surveyor ref | str | 12 |
| settlement date | date | 8 |
| reserve amount | dec | 15 |
| remarks | str | 120 |
| created by | str | 12 |
| vessel name | str | 40 |
| peril code | code | 4 |
| quantity | int | 9 |

Owner: Underwriting team.
