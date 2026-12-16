# Emea2Offshore Coverage

Finance reconciles the emea2offshore coverage totals against the ledger at the end of each period.
Every change to a emea2offshore coverage is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| offshore ref | str | 16 |
| surveyor ref | str | 12 |
| broker ref | str | 14 |
| gross amount | dec | 15 |
| country code | code | 2 |
| insured name | str | 60 |
| treaty ref | str | 12 |
| voyage ref | str | 16 |
| effective date | date | 8 |
| created ts | ts | 26 |
| contact email | str | 80 |
| port of discharge | str | 5 |
| net amount | dec | 15 |

Owner: Underwriting team.
