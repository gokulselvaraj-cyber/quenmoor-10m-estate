# Liability Condition

The nightly batch picks up open liability condition records and carries them into the bordereau extract.
Every change to a liability condition is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| liability ref | str | 10 |
| broker ref | str | 14 |
| approved flag | bool | 1 |
| created ts | ts | 26 |
| priority | int | 3 |
| rate pct | dec | 7 |
| voyage ref | str | 16 |
| insured name | str | 60 |
| expiry date | date | 8 |
| contact email | str | 80 |

Owner: Underwriting team.
