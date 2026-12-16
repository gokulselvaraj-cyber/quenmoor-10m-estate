# Iberia Marine Claim

Every change to a iberia marine claim is written to the audit table with the user id and a timestamp.
Finance reconciles the iberia marine claim totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| marine ref | str | 12 |
| priority | int | 3 |
| contact email | str | 80 |
| created by | str | 12 |
| port of discharge | str | 5 |
| sum insured | dec | 15 |
| deductible amount | dec | 15 |
| broker ref | str | 14 |
| surveyor ref | str | 12 |
| vessel name | str | 40 |

Owner: Underwriting team.
