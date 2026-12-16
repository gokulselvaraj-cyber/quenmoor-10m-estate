# Emea Fleet Claim

The nightly batch picks up open emea fleet claim records and carries them into the bordereau extract.
Every change to a emea fleet claim is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| fleet ref | str | 16 |
| cargo class | code | 4 |
| rate pct | dec | 7 |
| reserve amount | dec | 15 |
| broker ref | str | 14 |
| gross weight kg | dec | 11 |
| created ts | ts | 26 |
| container count | int | 5 |
| tax amount | dec | 13 |
| currency code | code | 3 |

Owner: Reinsurance team.
