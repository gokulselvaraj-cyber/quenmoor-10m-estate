# Amer1Hull Journal

Every change to a amer1hull journal is written to the audit table with the user id and a timestamp.
The nightly batch picks up open amer1hull journal records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| hull ref | str | 16 |
| port of discharge | str | 5 |
| surveyor ref | str | 12 |
| tax amount | dec | 13 |
| reserve amount | dec | 15 |
| insured name | str | 60 |
| remarks | str | 120 |
| settlement date | date | 8 |
| priority | int | 3 |
| created ts | ts | 26 |

Owner: Operations team.
