# Levant Cargo Inspection

The nightly batch picks up open levant cargo inspection records and carries them into the bordereau extract.
Every change to a levant cargo inspection is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| cargo ref | str | 10 |
| cancelled flag | bool | 1 |
| rate pct | dec | 7 |
| created by | str | 12 |
| status code | code | 3 |
| lien flag | bool | 1 |
| vessel name | str | 40 |
| broker ref | str | 14 |

Owner: Claims team.
