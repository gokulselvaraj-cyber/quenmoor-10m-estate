# Levant2Liability Adjuster

The nightly batch picks up open levant2liability adjuster records and carries them into the bordereau extract.
Every change to a levant2liability adjuster is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| liability ref | str | 10 |
| cancelled flag | bool | 1 |
| gross weight kg | dec | 11 |
| container count | int | 5 |
| insured name | str | 60 |
| created by | str | 12 |
| net amount | dec | 15 |
| lien flag | bool | 1 |
| surveyor ref | str | 12 |
| created ts | ts | 26 |

Owner: Underwriting team.
