# Emea1Inland Settlement

Every change to a emea1inland settlement is written to the audit table with the user id and a timestamp.
Every change to a emea1inland settlement is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| inland ref | str | 12 |
| expiry date | date | 8 |
| broker ref | str | 14 |
| country code | code | 2 |
| net amount | dec | 15 |
| surveyor ref | str | 12 |
| rate pct | dec | 7 |
| approved flag | bool | 1 |
| peril code | code | 4 |
| priority | int | 3 |
| updated ts | ts | 26 |
| created ts | ts | 26 |

Owner: Reinsurance team.
