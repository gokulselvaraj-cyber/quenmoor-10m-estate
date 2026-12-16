# Broker Certificate

Every change to a broker certificate is written to the audit table with the user id and a timestamp.
Finance reconciles the broker certificate totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| broker ref | str | 12 |
| contact email | str | 80 |
| remarks | str | 120 |
| expiry date | date | 8 |
| voyage ref | str | 16 |
| lien flag | bool | 1 |
| status code | code | 3 |
| container count | int | 5 |
| created ts | ts | 26 |
| surveyor ref | str | 12 |
| priority | int | 3 |
| created by | str | 12 |
| cancelled flag | bool | 1 |

Owner: Underwriting team.
