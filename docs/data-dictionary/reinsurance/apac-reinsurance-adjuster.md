# Apac Reinsurance Adjuster

The apac reinsurance adjuster is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a apac reinsurance adjuster is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| reinsurance ref | str | 12 |
| sum insured | dec | 15 |
| lien flag | bool | 1 |
| updated ts | ts | 26 |
| insured name | str | 60 |
| rate pct | dec | 7 |
| expiry date | date | 8 |
| voyage ref | str | 16 |
| reserve amount | dec | 15 |
| surveyor ref | str | 12 |
| created ts | ts | 26 |
| priority | int | 3 |
| container count | int | 5 |

Owner: Claims team.
