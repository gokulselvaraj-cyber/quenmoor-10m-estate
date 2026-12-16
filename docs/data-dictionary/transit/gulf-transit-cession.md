# Gulf Transit Cession

Finance reconciles the gulf transit cession totals against the ledger at the end of each period.
Every change to a gulf transit cession is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| transit ref | str | 10 |
| gross amount | dec | 15 |
| remarks | str | 120 |
| broker ref | str | 14 |
| updated ts | ts | 26 |
| expiry date | date | 8 |
| net amount | dec | 15 |
| created ts | ts | 26 |

Owner: Underwriting team.
