# Emea2Marine Warranty

Every change to a emea2marine warranty is written to the audit table with the user id and a timestamp.
The nightly batch picks up open emea2marine warranty records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| marine ref | str | 16 |
| updated ts | ts | 26 |
| surveyor ref | str | 12 |
| peril code | code | 4 |
| deductible amount | dec | 15 |
| cargo class | code | 4 |
| status code | code | 3 |
| port of discharge | str | 5 |
| effective date | date | 8 |
| tax amount | dec | 13 |
| expiry date | date | 8 |
| rate pct | dec | 7 |
| remarks | str | 120 |

Owner: Operations team.
