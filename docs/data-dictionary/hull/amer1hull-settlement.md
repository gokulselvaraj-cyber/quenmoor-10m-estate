# Amer1Hull Settlement

Every change to a amer1hull settlement is written to the audit table with the user id and a timestamp.
The nightly batch picks up open amer1hull settlement records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| hull ref | str | 10 |
| broker ref | str | 14 |
| treaty ref | str | 12 |
| contact email | str | 80 |
| line count | int | 5 |
| port of loading | str | 5 |
| vessel name | str | 40 |
| updated ts | ts | 26 |
| deductible amount | dec | 15 |
| created by | str | 12 |

Owner: Reinsurance team.
