# Emea2Project Treaty

Underwriting authority limits apply to the emea2project treaty; amounts above the limit go to a referral queue.
Every change to a emea2project treaty is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| project ref | str | 12 |
| effective date | date | 8 |
| rate pct | dec | 7 |
| surveyor ref | str | 12 |
| port of discharge | str | 5 |
| deductible amount | dec | 15 |
| broker ref | str | 14 |
| created by | str | 12 |
| gross amount | dec | 15 |
| remarks | str | 120 |
| cargo class | code | 4 |
| quantity | int | 9 |
| port of loading | str | 5 |

Owner: Operations team.
