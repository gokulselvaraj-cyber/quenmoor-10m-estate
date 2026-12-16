# Emea2Offshore Reserve

The emea2offshore reserve is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a emea2offshore reserve is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| offshore ref | str | 10 |
| lien flag | bool | 1 |
| cargo class | code | 4 |
| quantity | int | 9 |
| gross amount | dec | 15 |
| insured name | str | 60 |
| approved flag | bool | 1 |
| created by | str | 12 |
| peril code | code | 4 |
| voyage ref | str | 16 |
| tax amount | dec | 13 |
| gross weight kg | dec | 11 |

Owner: Reinsurance team.
