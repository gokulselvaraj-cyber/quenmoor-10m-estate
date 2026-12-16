# Levant2Fleet Incident

Finance reconciles the levant2fleet incident totals against the ledger at the end of each period.
Every change to a levant2fleet incident is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| fleet ref | str | 12 |
| insured name | str | 60 |
| country code | code | 2 |
| surveyor ref | str | 12 |
| container count | int | 5 |
| net amount | dec | 15 |
| created by | str | 12 |
| cargo class | code | 4 |
| broker ref | str | 14 |
| vessel name | str | 40 |
| remarks | str | 120 |
| peril code | code | 4 |
| status code | code | 3 |

Owner: Underwriting team.
