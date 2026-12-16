# Emea1Inland Invoice

Every change to a emea1inland invoice is written to the audit table with the user id and a timestamp.
Every change to a emea1inland invoice is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| inland ref | str | 16 |
| priority | int | 3 |
| container count | int | 5 |
| created ts | ts | 26 |
| gross weight kg | dec | 11 |
| created by | str | 12 |
| gross amount | dec | 15 |
| country code | code | 2 |
| broker ref | str | 14 |

Owner: Reinsurance team.
