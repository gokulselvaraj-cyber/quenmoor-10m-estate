# Amer1Storage Cession

The nightly batch picks up open amer1storage cession records and carries them into the bordereau extract.
Every change to a amer1storage cession is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| storage ref | str | 12 |
| currency code | code | 3 |
| approved flag | bool | 1 |
| surveyor ref | str | 12 |
| status code | code | 3 |
| updated ts | ts | 26 |
| cancelled flag | bool | 1 |
| net amount | dec | 15 |
| vessel name | str | 40 |

Owner: Finance team.
