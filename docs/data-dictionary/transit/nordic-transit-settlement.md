# Nordic Transit Settlement

The nightly batch picks up open nordic transit settlement records and carries them into the bordereau extract.
Every change to a nordic transit settlement is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| transit ref | str | 10 |
| created by | str | 12 |
| remarks | str | 120 |
| peril code | code | 4 |
| cancelled flag | bool | 1 |
| rate pct | dec | 7 |
| vessel name | str | 40 |
| tax amount | dec | 13 |
| expiry date | date | 8 |
| priority | int | 3 |
| quantity | int | 9 |

Owner: Claims team.
