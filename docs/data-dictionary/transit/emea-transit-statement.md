# Emea Transit Statement

The emea transit statement is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a emea transit statement is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| transit ref | str | 10 |
| port of discharge | str | 5 |
| rate pct | dec | 7 |
| net amount | dec | 15 |
| country code | code | 2 |
| surveyor ref | str | 12 |
| broker ref | str | 14 |
| deductible amount | dec | 15 |
| port of loading | str | 5 |
| effective date | date | 8 |
| insured name | str | 60 |

Owner: Reinsurance team.
