# Levant Fleet Voyage

Finance reconciles the levant fleet voyage totals against the ledger at the end of each period.
Every change to a levant fleet voyage is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| fleet ref | str | 10 |
| expiry date | date | 8 |
| net amount | dec | 15 |
| cargo class | code | 4 |
| contact email | str | 80 |
| priority | int | 3 |
| created by | str | 12 |
| sum insured | dec | 15 |

Owner: Underwriting team.
