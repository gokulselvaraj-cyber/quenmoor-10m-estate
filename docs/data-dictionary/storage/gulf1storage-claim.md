# Gulf1Storage Claim

The nightly batch picks up open gulf1storage claim records and carries them into the bordereau extract.
Every change to a gulf1storage claim is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| storage ref | str | 16 |
| cargo class | code | 4 |
| peril code | code | 4 |
| line count | int | 5 |
| country code | code | 2 |
| gross weight kg | dec | 11 |
| updated ts | ts | 26 |
| created by | str | 12 |
| broker ref | str | 14 |
| container count | int | 5 |
| vessel name | str | 40 |
| approved flag | bool | 1 |

Owner: Reinsurance team.
