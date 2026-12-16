# Iberia1Hull Port

Every change to a iberia1hull port is written to the audit table with the user id and a timestamp.
The nightly batch picks up open iberia1hull port records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| hull ref | str | 12 |
| approved flag | bool | 1 |
| rate pct | dec | 7 |
| broker ref | str | 14 |
| created ts | ts | 26 |
| lien flag | bool | 1 |
| cancelled flag | bool | 1 |
| insured name | str | 60 |
| quantity | int | 9 |
| updated ts | ts | 26 |
| net amount | dec | 15 |
| port of loading | str | 5 |
| tax amount | dec | 13 |

Owner: Underwriting team.
