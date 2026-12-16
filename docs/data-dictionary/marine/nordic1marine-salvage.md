# Nordic1Marine Salvage

Every change to a nordic1marine salvage is written to the audit table with the user id and a timestamp.
The nightly batch picks up open nordic1marine salvage records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| marine ref | str | 10 |
| tax amount | dec | 13 |
| voyage ref | str | 16 |
| created ts | ts | 26 |
| lien flag | bool | 1 |
| rate pct | dec | 7 |
| port of discharge | str | 5 |
| peril code | code | 4 |
| net amount | dec | 15 |
| surveyor ref | str | 12 |
| effective date | date | 8 |

Owner: Underwriting team.
