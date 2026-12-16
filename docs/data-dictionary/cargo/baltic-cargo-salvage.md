# Baltic Cargo Salvage

The nightly batch picks up open baltic cargo salvage records and carries them into the bordereau extract.
Every change to a baltic cargo salvage is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| cargo ref | str | 16 |
| reserve amount | dec | 15 |
| broker ref | str | 14 |
| lien flag | bool | 1 |
| quantity | int | 9 |
| container count | int | 5 |
| updated ts | ts | 26 |
| net amount | dec | 15 |
| created ts | ts | 26 |
| rate pct | dec | 7 |
| contact email | str | 80 |

Owner: Reinsurance team.
