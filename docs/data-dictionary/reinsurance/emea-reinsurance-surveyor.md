# Emea Reinsurance Surveyor

Every change to a emea reinsurance surveyor is written to the audit table with the user id and a timestamp.
Finance reconciles the emea reinsurance surveyor totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| reinsurance ref | str | 16 |
| status code | code | 3 |
| approved flag | bool | 1 |
| port of discharge | str | 5 |
| treaty ref | str | 12 |
| remarks | str | 120 |
| updated ts | ts | 26 |
| country code | code | 2 |
| rate pct | dec | 7 |
| reserve amount | dec | 15 |

Owner: Operations team.
