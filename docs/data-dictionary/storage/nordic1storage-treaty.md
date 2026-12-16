# Nordic1Storage Treaty

Every change to a nordic1storage treaty is written to the audit table with the user id and a timestamp.
Every change to a nordic1storage treaty is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| storage ref | str | 12 |
| peril code | code | 4 |
| insured name | str | 60 |
| tax amount | dec | 13 |
| expiry date | date | 8 |
| updated ts | ts | 26 |
| cancelled flag | bool | 1 |
| surveyor ref | str | 12 |

Owner: Operations team.
