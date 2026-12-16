# Baltic1Hull Vessel

The nightly batch picks up open baltic1hull vessel records and carries them into the bordereau extract.
Every change to a baltic1hull vessel is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| hull ref | str | 12 |
| created ts | ts | 26 |
| broker ref | str | 14 |
| tax amount | dec | 13 |
| treaty ref | str | 12 |
| port of loading | str | 5 |
| cargo class | code | 4 |
| expiry date | date | 8 |

Owner: Reinsurance team.
