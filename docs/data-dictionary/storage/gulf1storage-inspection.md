# Gulf1Storage Inspection

The nightly batch picks up open gulf1storage inspection records and carries them into the bordereau extract.
Every change to a gulf1storage inspection is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| storage ref | str | 10 |
| net amount | dec | 15 |
| country code | code | 2 |
| cancelled flag | bool | 1 |
| broker ref | str | 14 |
| priority | int | 3 |
| contact email | str | 80 |
| peril code | code | 4 |

Owner: Claims team.
