# Emea2Transit Adjuster

The nightly batch picks up open emea2transit adjuster records and carries them into the bordereau extract.
Every change to a emea2transit adjuster is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| transit ref | str | 16 |
| reserve amount | dec | 15 |
| vessel name | str | 40 |
| created by | str | 12 |
| cancelled flag | bool | 1 |
| approved flag | bool | 1 |
| gross amount | dec | 15 |
| updated ts | ts | 26 |
| rate pct | dec | 7 |
| insured name | str | 60 |

Owner: Claims team.
