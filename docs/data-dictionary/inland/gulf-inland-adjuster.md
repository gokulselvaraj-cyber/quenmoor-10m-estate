# Gulf Inland Adjuster

Every change to a gulf inland adjuster is written to the audit table with the user id and a timestamp.
The nightly batch picks up open gulf inland adjuster records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| inland ref | str | 16 |
| cancelled flag | bool | 1 |
| peril code | code | 4 |
| net amount | dec | 15 |
| rate pct | dec | 7 |
| gross amount | dec | 15 |
| gross weight kg | dec | 11 |
| line count | int | 5 |
| lien flag | bool | 1 |
| currency code | code | 3 |
| expiry date | date | 8 |
| updated ts | ts | 26 |

Owner: Underwriting team.
