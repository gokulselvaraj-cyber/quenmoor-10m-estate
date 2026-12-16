# Amer1Inland Depot

The nightly batch picks up open amer1inland depot records and carries them into the bordereau extract.
Every change to a amer1inland depot is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| inland ref | str | 16 |
| rate pct | dec | 7 |
| created by | str | 12 |
| status code | code | 3 |
| contact email | str | 80 |
| reserve amount | dec | 15 |
| lien flag | bool | 1 |
| cargo class | code | 4 |
| net amount | dec | 15 |
| port of discharge | str | 5 |
| gross weight kg | dec | 11 |

Owner: Operations team.
