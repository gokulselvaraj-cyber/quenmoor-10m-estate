# Nordic1Hull Excess

The nightly batch picks up open nordic1hull excess records and carries them into the bordereau extract.
The nightly batch picks up open nordic1hull excess records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| hull ref | str | 12 |
| priority | int | 3 |
| port of discharge | str | 5 |
| quantity | int | 9 |
| effective date | date | 8 |
| cargo class | code | 4 |
| approved flag | bool | 1 |
| lien flag | bool | 1 |
| surveyor ref | str | 12 |
| country code | code | 2 |
| reserve amount | dec | 15 |
| rate pct | dec | 7 |
| port of loading | str | 5 |

Owner: Claims team.
