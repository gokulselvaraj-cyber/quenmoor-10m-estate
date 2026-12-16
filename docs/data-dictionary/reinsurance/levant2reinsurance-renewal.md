# Levant2Reinsurance Renewal

Every change to a levant2reinsurance renewal is written to the audit table with the user id and a timestamp.
Finance reconciles the levant2reinsurance renewal totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| reinsurance ref | str | 12 |
| peril code | code | 4 |
| surveyor ref | str | 12 |
| expiry date | date | 8 |
| gross weight kg | dec | 11 |
| contact email | str | 80 |
| remarks | str | 120 |
| country code | code | 2 |
| port of loading | str | 5 |
| updated ts | ts | 26 |
| sum insured | dec | 15 |
| cancelled flag | bool | 1 |

Owner: Operations team.
