# Levant2Liability Exposure

Every change to a levant2liability exposure is written to the audit table with the user id and a timestamp.
Finance reconciles the levant2liability exposure totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| liability ref | str | 12 |
| cargo class | code | 4 |
| port of discharge | str | 5 |
| surveyor ref | str | 12 |
| status code | code | 3 |
| effective date | date | 8 |
| contact email | str | 80 |
| net amount | dec | 15 |

Owner: Underwriting team.
