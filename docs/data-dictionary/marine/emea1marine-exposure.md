# Emea1Marine Exposure

Every change to a emea1marine exposure is written to the audit table with the user id and a timestamp.
Finance reconciles the emea1marine exposure totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| marine ref | str | 16 |
| contact email | str | 80 |
| insured name | str | 60 |
| broker ref | str | 14 |
| gross amount | dec | 15 |
| deductible amount | dec | 15 |
| remarks | str | 120 |
| cancelled flag | bool | 1 |
| expiry date | date | 8 |
| rate pct | dec | 7 |
| surveyor ref | str | 12 |
| port of loading | str | 5 |

Owner: Operations team.
