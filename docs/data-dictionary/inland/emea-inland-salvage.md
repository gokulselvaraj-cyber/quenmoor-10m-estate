# Emea Inland Salvage

The emea inland salvage is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a emea inland salvage is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| inland ref | str | 12 |
| port of discharge | str | 5 |
| created ts | ts | 26 |
| rate pct | dec | 7 |
| effective date | date | 8 |
| deductible amount | dec | 15 |
| vessel name | str | 40 |
| insured name | str | 60 |
| created by | str | 12 |
| gross amount | dec | 15 |
| tax amount | dec | 13 |
| broker ref | str | 14 |

Owner: Claims team.
