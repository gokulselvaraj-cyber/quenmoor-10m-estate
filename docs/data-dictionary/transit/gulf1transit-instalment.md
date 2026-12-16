# Gulf1Transit Instalment

Every change to a gulf1transit instalment is written to the audit table with the user id and a timestamp.
Finance reconciles the gulf1transit instalment totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| transit ref | str | 12 |
| gross amount | dec | 15 |
| rate pct | dec | 7 |
| port of discharge | str | 5 |
| tax amount | dec | 13 |
| sum insured | dec | 15 |
| settlement date | date | 8 |
| voyage ref | str | 16 |
| container count | int | 5 |
| contact email | str | 80 |
| port of loading | str | 5 |
| net amount | dec | 15 |

Owner: Claims team.
