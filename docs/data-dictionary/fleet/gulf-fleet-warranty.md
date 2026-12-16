# Gulf Fleet Warranty

The nightly batch picks up open gulf fleet warranty records and carries them into the bordereau extract.
The nightly batch picks up open gulf fleet warranty records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| fleet ref | str | 16 |
| peril code | code | 4 |
| rate pct | dec | 7 |
| created ts | ts | 26 |
| broker ref | str | 14 |
| country code | code | 2 |
| approved flag | bool | 1 |
| treaty ref | str | 12 |
| cancelled flag | bool | 1 |
| gross amount | dec | 15 |
| deductible amount | dec | 15 |
| port of loading | str | 5 |

Owner: Claims team.
