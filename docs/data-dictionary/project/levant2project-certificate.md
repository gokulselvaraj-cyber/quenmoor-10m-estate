# Levant2Project Certificate

Every change to a levant2project certificate is written to the audit table with the user id and a timestamp.
Finance reconciles the levant2project certificate totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| project ref | str | 10 |
| contact email | str | 80 |
| reserve amount | dec | 15 |
| port of discharge | str | 5 |
| port of loading | str | 5 |
| remarks | str | 120 |
| container count | int | 5 |
| sum insured | dec | 15 |
| updated ts | ts | 26 |
| peril code | code | 4 |
| approved flag | bool | 1 |
| priority | int | 3 |

Owner: Underwriting team.
