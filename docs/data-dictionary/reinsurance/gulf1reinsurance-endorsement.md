# Gulf1Reinsurance Endorsement

Every change to a gulf1reinsurance endorsement is written to the audit table with the user id and a timestamp.
Finance reconciles the gulf1reinsurance endorsement totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| reinsurance ref | str | 16 |
| insured name | str | 60 |
| port of discharge | str | 5 |
| tax amount | dec | 13 |
| peril code | code | 4 |
| approved flag | bool | 1 |
| net amount | dec | 15 |
| contact email | str | 80 |
| priority | int | 3 |
| reserve amount | dec | 15 |

Owner: Underwriting team.
