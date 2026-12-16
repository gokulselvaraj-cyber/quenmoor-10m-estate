# Emea1Storage Claim

The emea1storage claim is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a emea1storage claim is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| storage ref | str | 16 |
| net amount | dec | 15 |
| approved flag | bool | 1 |
| insured name | str | 60 |
| updated ts | ts | 26 |
| quantity | int | 9 |
| created ts | ts | 26 |
| tax amount | dec | 13 |
| port of discharge | str | 5 |

Owner: Claims team.
