# Nordic1Liability Salvage

The nightly batch picks up open nordic1liability salvage records and carries them into the bordereau extract.
Every change to a nordic1liability salvage is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| liability ref | str | 12 |
| currency code | code | 3 |
| tax amount | dec | 13 |
| reserve amount | dec | 15 |
| remarks | str | 120 |
| gross weight kg | dec | 11 |
| port of loading | str | 5 |
| rate pct | dec | 7 |
| container count | int | 5 |
| vessel name | str | 40 |
| updated ts | ts | 26 |
| insured name | str | 60 |

Owner: Claims team.
