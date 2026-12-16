# Emea1Broker Quote

The nightly batch picks up open emea1broker quote records and carries them into the bordereau extract.
Every change to a emea1broker quote is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| broker ref | str | 10 |
| port of loading | str | 5 |
| cargo class | code | 4 |
| created ts | ts | 26 |
| lien flag | bool | 1 |
| country code | code | 2 |
| gross amount | dec | 15 |
| reserve amount | dec | 15 |
| expiry date | date | 8 |
| created by | str | 12 |
| peril code | code | 4 |
| vessel name | str | 40 |

Owner: Operations team.
