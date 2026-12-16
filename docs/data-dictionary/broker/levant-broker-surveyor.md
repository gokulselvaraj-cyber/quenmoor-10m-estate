# Levant Broker Surveyor

Every change to a levant broker surveyor is written to the audit table with the user id and a timestamp.
Finance reconciles the levant broker surveyor totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| broker ref | str | 16 |
| insured name | str | 60 |
| vessel name | str | 40 |
| sum insured | dec | 15 |
| port of loading | str | 5 |
| priority | int | 3 |
| effective date | date | 8 |
| net amount | dec | 15 |
| line count | int | 5 |
| port of discharge | str | 5 |
| rate pct | dec | 7 |

Owner: Underwriting team.
